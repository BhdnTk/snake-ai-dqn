set(SOURCES
    game/game.cpp
    neural/agent.cpp
    neural/matrix.cpp
    neural/neural_net.cpp
    )

add_executable(snake_train train.cpp ${SOURCES})

add_executable(snake_play play.cpp ${SOURCES})

find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})
target_link_libraries(snake_play PRIVATE ${CURSES_LIBRARIES})