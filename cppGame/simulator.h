#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "utility.h"
#include "renderer.h"
#include "snake.h"
#include "win32_platform.h"

extern GameObject* gameBoard[GAME_WIDTH][GAME_HEIGHT];
extern SnakeList* snakeList;
extern Apple* apple;

#define snakeHeadX snakeList->head->segment->x
#define snakeHeadY snakeList->head->segment->y
#define snakeTailX snakeList->tail->segment->x
#define snakeTailY snakeList->tail->segment->y

void initializeSnake();
void drawBoard();
void spawnApple();
void moveSnake(int direction);
void resetGame();

#endif