#include <iostream>
#include <cstdlib>
#include <ctime>

#include "utility.h"
#include "renderer.h"
#include "snake.h"
#include "simulator.h"
#include "win32_platform.h"

GameObject* gameBoard[GAME_WIDTH][GAME_HEIGHT] = {nullptr};
SnakeList* snakeList = new SnakeList();
Apple *apple = nullptr;

void initializeSnake() {
	gameBoard[GAME_WIDTH/4][GAME_HEIGHT/2] = snakeList->head->segment;
	gameBoard[GAME_WIDTH / 4][10]->x = GAME_WIDTH / 4;
	gameBoard[GAME_WIDTH / 4][10]->y = GAME_HEIGHT / 2;
	gameBoard[GAME_WIDTH / 4 -1][10] = snakeList->tail->next->segment;
	gameBoard[GAME_WIDTH / 4 -1][10]->x = GAME_WIDTH / 4-1;
	gameBoard[GAME_WIDTH / 4 -1][10]->y = GAME_HEIGHT / 2;
	gameBoard[GAME_WIDTH / 4-2][10] = snakeList->tail->segment;
	gameBoard[GAME_WIDTH / 4-2][10]->x = GAME_WIDTH / 4-2;
	gameBoard[GAME_WIDTH / 4-2][10]->y = GAME_HEIGHT / 2;
}

void drawBoard() {
	for (int x = 0; x < GAME_WIDTH; x++) {
		for (int y = 0; y < GAME_HEIGHT; y++) {
			if (gameBoard[x][y] != nullptr) {
				gameBoard[x][y]->draw(x, y);
			}
		}
	}
}

void spawnApple() {
	if (apple == nullptr) {//if there isnt already an apple
		//1. pick a random spot on the board
		srand(time(0));
		int x = rand() % GAME_WIDTH;
		int y = rand() % GAME_HEIGHT;

		//2. if that spot is not empty
		if (gameBoard[x][y] != nullptr)
			spawnApple(); //try again
		else {
			//put an apple there
			gameBoard[x][y] = new Apple();
			gameBoard[x][y]->x = x;
			gameBoard[x][y]->y = y;
			apple = (Apple*)gameBoard[x][y];
		}
	}
}

void moveSnake(int direction) {
	//find x and y to move to
	int xMoveTo = -1;
	int yMoveTo = -1;
	if (direction == RIGHT) {
		xMoveTo = snakeHeadX+1;
		yMoveTo = snakeHeadY;
	}
	else if (direction == LEFT) {
		xMoveTo = snakeHeadX-1;
		yMoveTo = snakeHeadY;
	}
	else if (direction == UP) {
		xMoveTo = snakeHeadX;
		yMoveTo = snakeHeadY+1;
	}
	else if (direction == DOWN) {
		xMoveTo = snakeHeadX;
		yMoveTo = snakeHeadY-1;
	}

	//if the place to move to is out of bounds
	if (xMoveTo > GAME_WIDTH-1 || xMoveTo < 0 || yMoveTo > GAME_HEIGHT-1 || yMoveTo < 0) {
		lost = true;
		inMenu = true;
		return;
	}
	
	//if the place to move to is the Apple
	if(xMoveTo == apple->x && yMoveTo == apple->y) {
		//increment score
		score++;
		//dont move the tail
		//free the apple
		gameBoard[apple->x][apple->y] = nullptr;
		free(apple);
		apple = nullptr;
		//move the head
		snakeList->head->next = new Node();
		snakeList->head = snakeList->head->next;
		gameBoard[xMoveTo][yMoveTo] = snakeList->head->segment;
		gameBoard[xMoveTo][yMoveTo]->x = xMoveTo;
		gameBoard[xMoveTo][yMoveTo]->y = yMoveTo;
		//spawn a new apple
		spawnApple();
	}
	else {
		//move the tail
			//save a pointer to the old tail node
		Node* oldTail = snakeList->tail;
		Node* newTail = snakeList->tail->next;
			//set the gameboard at the saved position to nullptr 
		gameBoard[oldTail->segment->x][oldTail->segment->y] = nullptr;
			//free the old tail (segment and node)
		free(oldTail->segment);
		free(oldTail);
			//make tail pointer point to tails next instead
		snakeList->tail = newTail;
		
		//if the place to move to is a snakeBody (already know its not an apple)
		if (gameBoard[xMoveTo][yMoveTo]!=nullptr) {
			//lose
			lost = true;
			inMenu = true;
			return;
		}
		//move the head
		snakeList->head->next = new Node();
		snakeList->head = snakeList->head->next;
		gameBoard[xMoveTo][yMoveTo] = snakeList->head->segment;
		gameBoard[xMoveTo][yMoveTo]->x = xMoveTo;
		gameBoard[xMoveTo][yMoveTo]->y = yMoveTo;
	}
}

void resetGame() {
	//clear the snake
	if (snakeList!=nullptr) {
		Node* cur = snakeList->tail;
		while (cur != nullptr) {
			gameBoard[cur->segment->x][cur->segment->y] = nullptr;
			free(cur->segment);
			Node* temp = cur;
			cur = cur->next;
			free(temp);
		}
		free(snakeList);
		snakeList = new SnakeList;
	}
	
	//clear the apple
	if (apple!=nullptr) {
		gameBoard[apple->x][apple->y] = nullptr;
		free(apple);
		apple = nullptr;
	}
	
	//reset the board
	initializeSnake();
	spawnApple();
	lost = false;
	score = 0;
}