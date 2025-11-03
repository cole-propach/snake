#ifndef SNAKE_H
#define SNAKE_H

#include "utility.h"
#include "renderer.h"

struct GameObject {
	int x;
	int y;
	virtual void draw(u32 x, u32 y) {}
};

struct SnakeBody : public GameObject {
	void draw(u32 x, u32 y) override;
	void drawEyes(int direction);
};

struct Apple : public GameObject {
	void draw(u32 x, u32 y) override;
};

struct Node {
	SnakeBody* segment;
	Node* next;
	Node();
};

struct SnakeList {
	Node* head;
	Node* tail;
	SnakeList();
};

#endif
