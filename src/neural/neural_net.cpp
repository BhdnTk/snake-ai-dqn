#include "neural_net.h"
#include <iostream>
#include <fstream>

NeuralNetwork::NeuralNetwork(const std::vector<int>& topology, float learning_rate) 
    : topology(topology), learning_rate(learning_rate) {
    
    for (size_t i{0}; i < topology.size() - 1; ++i) {

        weights.emplace_back(topology[i], topology[i + 1]);
        weights.back().randomize();

        biases.emplace_back(1, topology[i + 1]);
        biases.back().randomize();

    }

    activations.resize(topology.size());
    pre_activations.resize(topology.size() -1);   

}


float NeuralNetwork::relu(float x) {
    return x > 0 ? x : 0.0f;
}

float NeuralNetwork::relu_d(float x) {
    return x > 0 ? 1.0f : 0.0f;
}

std::vector<float> NeuralNetwork::feed_forward(const std::vector<float>& input) {

    activations[0] = Matrix(1, topology[0], input);

    for (size_t i{0}; i < weights.size(); ++i) {

        Matrix z = Matrix::add(Matrix::matmul(activations[i], weights[i]), biases[i]);

        pre_activations[i] = z;

        activations[i + 1] = Matrix::apply(z, relu);

    }

    return activations.back().getData();

}


std::vector<float> NeuralNetwork::predict(const std::vector<float>& input) const {

    Matrix current_layer(1, topology[0], input);
    
    for (size_t i{0}; i < weights.size(); ++i) {

        current_layer = Matrix::apply(Matrix::add(Matrix::matmul(current_layer, weights[i]), biases[i]), relu);
    }

    return current_layer.getData();

}


void NeuralNetwork::copy_weights(const NeuralNetwork& other) {
    this->weights = other.weights;
    this->biases = other.biases;
}


void NeuralNetwork::save(const std::string& path) const {
    std::ofstream file(path);

    if (!file.is_open()) return;

    file << topology.size() << "\n";
    for (int s : topology) file << s << " ";
    file << "\n";  

    for (const auto& w : weights) {
        for (float val : w.getData()) file << val << " ";
        file << "\n";
    }

    for (const auto& b : biases) {
        for (float val : b.getData()) file << val << " ";
        file << "\n";
    }

    file.close();

}


void NeuralNetwork::load(const std::string& path) {
    std::ifstream file(path);

    if (!file.is_open()) return;

    size_t topology_size;
    if (!(file >> topology_size)) return;

    topology.resize(topology_size);
    for (size_t i{0}; i < topology_size; ++i) {
        file >> topology[i];
    }

    weights.clear();
    biases.clear();

    for (size_t i{0}; i < topology.size() - 1; ++i) {
        int rows = topology[i];
        int cols = topology[i + 1];
        std::vector<float> w_data(rows * cols);

        for (size_t j{0}; j < w_data.size(); ++j) {
            file >> w_data[j];
        }

        weights.emplace_back(rows, cols, w_data);

    }

    for (size_t i{0}; i < topology.size() - 1; ++i) {
        int rows = 1;
        int cols = topology[i + 1];
        std::vector<float> b_data(cols);

        for (size_t j{0}; j < b_data.size(); ++j) {
            file >> b_data[j];
        }

        biases.emplace_back(rows, cols, b_data);

    }

    activations.resize(topology.size());
    pre_activations.resize(topology.size() - 1);

    file.close();
}


void NeuralNetwork::backpropagation(const std::vector<float>& input, const std::vector<float>& target) {

    (void)feed_forward(input);

    Matrix expected(1, topology.back(), target);

    Matrix error = Matrix::sub(activations.back(), expected); // dL/dA

    for (int i = weights.size() - 1; i >= 0; --i) {

        Matrix dZ = Matrix::apply(pre_activations[i], relu_d); // dA/dZ

        Matrix grad_Z = Matrix::mul(error, dZ); // dL/dZ (dL/dA * dA/dZ)

        Matrix a_prev = activations[i];
        Matrix a_prev_t = Matrix::t(a_prev);

        Matrix grad_W = Matrix::matmul(a_prev_t, grad_Z); // dL/dW (A_prev_T * dL/dZ)
        Matrix grad_B = grad_Z;

        if (i > 0) {
            Matrix w_t = Matrix::t(weights[i]);

            error = Matrix::matmul(grad_Z, w_t); // new dL/dA for next iteration
        }

        //gradient descent

        grad_W.mul_(learning_rate);
        grad_B.mul_(learning_rate);

        weights[i] = Matrix::sub(weights[i], grad_W); // W = W - lr * dL/dW
        biases[i] = Matrix::sub(biases[i], grad_B); // B = B - lr * dL/dB

    }

}