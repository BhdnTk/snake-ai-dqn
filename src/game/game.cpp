#include "game.h"
#include <cstdlib>
#include <ctime>

Game::Game() {
    srand(static_cast<unsigned int>(time(nullptr)));
    reset();
}

void Game::reset() {

    snake.clear();

    snake.push_back({WIDTH / 2, HEIGHT / 2});
    snake.push_back({WIDTH / 2 - 1, HEIGHT / 2});
    snake.push_back({WIDTH / 2 - 2, HEIGHT / 2});

    direction = Direction::RIGHT;
    game_over = false;
    score = 0;

    spawnFood();
}

void Game::spawnFood() {

    while (true) {

        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        bool onSnake = false;
        for (const auto &s : snake) {
            if (s.x == x && s.y == y) {
                onSnake = true;
                break;
            }
        }

        if (!onSnake) {
            food = {x, y};
            return;
        }

    }
}

float Game::step(Direction dir) {

    if (game_over) return 0.0f;

    if ((direction == Direction::UP && dir != Direction::DOWN) ||
        (direction == Direction::LEFT && dir != Direction::RIGHT) ||
        (direction == Direction::RIGHT && dir != Direction::LEFT) ||
        (direction == Direction::DOWN && dir != Direction::UP)) {

        direction = dir;
        
    }

    Point head = snake.front();

    switch (direction) {
    case Direction::UP:
        head.y--;
        break;
    case Direction::DOWN:
        head.y++;
        break;
    case Direction::LEFT:
        head.x--;
        break;
    case Direction::RIGHT:
        head.x++;
        break;
    }

    if ((head.x < 0 || head.x >= WIDTH) ||
        (head.y < 0 || head.y >= HEIGHT)) {
        game_over = true;
        return -10.0f;
    }

    for (const auto &s : snake) {
        if (s == head) {
            game_over = true;
            return -10.0f;
        }
    }

    snake.insert(snake.begin(), head);

    if (head == food) {
        ++score;
        spawnFood();
        return 10.0f;
    }
    else {
        snake.pop_back();
        return -0.1f;
    }
}

int Game::getIndex(int x, int y) const {
    return y * WIDTH + x;
}

std::vector<float> Game::getState() const {
    
    Point head = snake.front();

    bool dir_u = direction == Direction::UP;
    bool dir_d = direction == Direction::DOWN;
    bool dir_l = direction == Direction::LEFT;
    bool dir_r = direction == Direction::RIGHT;

    Point pt_up = {head.x, head.y - 1};
    Point pt_down = {head.x, head.y + 1};
    Point pt_left = {head.x - 1, head.y};
    Point pt_right = {head.x + 1, head.y};

    auto isCollision = [&](const Point& pt) {
        if (pt.x < 0 || pt.x >= WIDTH || pt.y < 0 || pt.y >= HEIGHT) return true;

        for (const auto& s : snake) {
            if (s == pt) return true;
        }

        return false;
    };

    bool danger_straight = (dir_u && isCollision(pt_up)) ||
                           (dir_d && isCollision(pt_down)) ||
                           (dir_l && isCollision(pt_left)) ||
                           (dir_r && isCollision(pt_right)); 
                    
    bool danger_right = (dir_u && isCollision(pt_right)) ||
                       (dir_d && isCollision(pt_left)) ||
                       (dir_l && isCollision(pt_up)) ||
                       (dir_r && isCollision(pt_down)); 
    
    bool danger_left = (dir_u && isCollision(pt_left)) ||
                        (dir_d && isCollision(pt_right)) ||
                        (dir_l && isCollision(pt_down)) ||
                        (dir_r && isCollision(pt_up)); 

    
    bool food_u = food.y < head.y;
    bool food_d = food.y > head.y;
    bool food_l = food.x < head.x;
    bool food_r = food.x > head.x;

    std::vector<float> state = {
        static_cast<float>(danger_straight),
        static_cast<float>(danger_right),
        static_cast<float>(danger_left),
        
        static_cast<float>(dir_u),
        static_cast<float>(dir_d),
        static_cast<float>(dir_l),
        static_cast<float>(dir_r),

        static_cast<float>(food_u),
        static_cast<float>(food_d),
        static_cast<float>(food_l),
        static_cast<float>(food_r),
    };

    return state;
}