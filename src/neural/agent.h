#ifndef AGENT_H
#define AGENT_H
#include <vector>
#include <deque>
#include <random>
#include "../game/game.h"
#include "neural_net.h"

struct Buffer {
    std::vector<float> state;
    int action;
    float reward;
    std::vector<float> next_state;
    bool done;
};

class ReplayBuffer {
    private:
        std::deque<Buffer> memory;
        size_t capacity;

        std::mt19937 rng;

    public:

        ReplayBuffer(size_t capacity) : capacity(capacity) {
            std::random_device dev;
            rng.seed(dev());
        }

        void add(const Buffer& expierence) {
            if (memory.size() >= capacity) {
                memory.pop_front();
            }

            memory.push_back(expierence);

        }

        size_t size() const {
            return memory.size();
        }

        std::vector<Buffer> getRandomData(size_t batch_size = 64) {

            if (memory.empty()) {
                return {};
            }

            std::vector<Buffer> batch(batch_size);

            std::uniform_int_distribution<size_t> dist(0, memory.size() - 1);

            for (size_t i{0}; i < batch_size; ++i) {
                size_t random = dist(rng);
                batch[i] = memory[random];
            }

            return batch;

        }
};

class Agent {
    private:
        NeuralNetwork net;
        NeuralNetwork target_net;
        ReplayBuffer memory;

        float epsilon;
        float epsilon_min;
        float epsilon_decay;

        float gamma;

        std::mt19937 rng;
        std::uniform_real_distribution<float> chance;
        std::uniform_int_distribution<int> action;

    public:

        Agent(size_t memory_capacity, const std::vector<int>& topology);

        int getAction(const std::vector<float>& state);

        void remember(const std::vector<float>& state, int action, float reward, const std::vector<float>& next_state, bool done);

        void train(size_t batch_size = 64);

        void updateTarget();    

        void save(const std::string& path) const;
        void load(const std::string& path);
};

#endif