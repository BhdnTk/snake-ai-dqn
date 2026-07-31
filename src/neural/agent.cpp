#include "agent.h"

Agent::Agent(size_t memory_capacity, const std::vector<int>& topology) :
    net(topology),
    target_net(topology),
    memory(memory_capacity),
    epsilon(1.0f),
    epsilon_min(0.01f),
    epsilon_decay(0.99995f),
    gamma(0.95f),
    chance(0.0f, 1.0f),
    action(0, 3) {

        std::random_device dev;
        rng.seed(dev());

        updateTarget();
    }

int Agent::getAction(const std::vector<float>& state) {

    if (chance(rng) <= epsilon) {
        return action(rng);
    }

    std::vector<float> actions = net.predict(state);

    int best = 0;
    float max = actions[0];

    for (int i{1}; i < 4; ++i) {
        if (actions[i] > max) {
            max = actions[i];
            best = i;
        }
    }

    return best;

}

void Agent::remember(const std::vector<float>& state, int action, float reward, const std::vector<float>& next_state, bool done) {
    memory.add({state, action, reward, next_state, done});
}

void Agent::updateTarget() {
    target_net.copy_weights(net);
}

void Agent::train(size_t batch_size) {
    
    if (memory.size() < batch_size) {
        return;
    }

    std::vector<Buffer> batch = memory.getRandomData(batch_size);

    for (const Buffer& b : batch) {
        std::vector<float> target = net.predict(b.state);

        float max = 0.0f;

        if(!b.done) {
            std::vector<float> next = target_net.predict(b.next_state);

            max = next[0];

            for (int i = 1; i < 4; ++i) {
                if (next[i] > max) {
                    max = next[i];
                }
            }
        }


        target[b.action] = b.reward + (gamma * max);

        net.backpropagation(b.state, target);
    
    }

    if (epsilon > epsilon_min) {
        epsilon *= epsilon_decay;
    }

}


void Agent::save(const std::string& path) const {
    net.save(path);
}

void Agent::load(const std::string& path) {
    net.load(path);

    updateTarget();
}