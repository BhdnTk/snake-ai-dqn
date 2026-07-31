#include <iostream>
#include "neural/agent.h"
#include "game/game.h"


int main() {

    Game game;

    std::vector<int> topology = {11, 64, 64, 4};

    Agent agent(100000, topology);

    int episodes = 3500;
    int steps = 0;

    for (size_t i{0}; i < episodes; ++i) {
        game.reset();

        std::vector<float> state = game.getState();

        bool done = false;

        while(!done) {
            int action = agent.getAction(state);

            float reward = game.step(static_cast<Direction>(action));

            std::vector<float> next_state = game.getState();
            done = game.isGameOver();

            agent.remember(state, action, reward, next_state, done);

            agent.train(64);

            state = next_state;
            steps++;

            if (steps % 1000 == 0) agent.updateTarget();
        }

        std::cout << i << ", " << game.getScore() << std::endl;

    }

    agent.save("../models/brain.txt");

    return 0;
}