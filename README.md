# Implementation of the Classic "Snake" Game Controlled by a **Deep Q-Network (DQN)** Agent

![Gameplay](assets/gameplay.gif)

## Learning Process

![Learning Curve](assets/learning_curve.png)

As practice shows, after 1,000 games the results stabilize, so training further makes no sense. Due to the limitations of the current architecture, achieving a better result is difficult, and reaching a new level of efficiency would require a CNN.

## Project Architecture

The project is written entirely in pure C++ for a better understanding of deep learning algorithms and the internal logic of DQN without using third-party libraries:
The project is written entirely in pure C++ for a better understanding of deep learning algorithms and the internal logic of DQN without using third-party libraries:
* **`src/game/`** — Snake game logic and game board state.
* **`src/neural/`** — Custom deep learning module:
  * `matrix` — implementation of matrix operations.
  * `neural_net` — neural network layers, forward/backward propagation of error.
  * `agent` — DQN agent logic.
* **`src/train.cpp`** — Module for training the model and saving weights.
* **`src/play.cpp`** — Module for visualization and launching the game for the

## Future Plans and Optimization

The project will be supplemented and improved. To enhance the game and increase performance, I plan to implement the following improvements:
* [ ] **SIMD Instructions:** Vectorization of matrix multiplications to speed up neural network computations on the CPU.
* [ ] **CUDA Acceleration:** Transferring parallel computations to the graphics processing unit (GPU) for faster model training.
* [ ] **Convolutional Neural Networks (CNN):** Transitioning from vector inputs to full processing of the game board as an image for better spatial perception by the agent.