#include <iostream>
#include "neural/agent.h"
#include "game/game.h"
#include <ncurses.h>
#include <thread>
#include <chrono>


void draw(const Game& game) {
    clear();
    
    const auto& snake = game.getSnake();
    Point food = game.getFood();
    int score = game.getScore();

    for (size_t x{0}; x < WIDTH + 2; ++x) {
        mvprintw(0, x, "#");
        mvprintw(HEIGHT + 1, x, "#");
    }

    for (size_t y{0}; y < HEIGHT + 2; ++y) {
        mvprintw(y, 0, "#");
        mvprintw(y, WIDTH + 1, "#");
    }

    mvprintw(food.y + 1, food.x + 1, "@");

    for (size_t i{0}; i < snake.size(); ++i) {
        char s = (i == 0) ? '0' : 'o';
        mvprintw(snake[i].y + 1, snake[i].x + 1, "%c", s);
    }

    mvprintw(HEIGHT + 3, 0, "Score: %d", score);
    
    refresh();

}


int main() {

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    Game game;

    NeuralNetwork brain({11, 64, 64, 4}, 0.0001f);
    brain.load("../models/brain.txt");

    bool running = true;

    while (running && !game.isGameOver()) {
        int ch = getch();

        switch(ch) {
            case 'q': running = false; break;
        }

        std::vector<float> state = game.getState();

        std::vector<float> actions = brain.predict(state);

        int best = 0;   
        float max = actions[0];

        for (int i = 1; i < actions.size(); ++i) {
            if (actions[i] > max) {
                max = actions[i];
                best = i;
            }
        }

        Direction nextDir = static_cast<Direction>(best);

        game.step(nextDir);

        draw(game);

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    nodelay(stdscr, FALSE);
    refresh();
    getch();

    endwin();
    
    return 0;
}