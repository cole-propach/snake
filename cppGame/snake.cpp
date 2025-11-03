#include "utility.h"
#include "renderer.h"
#include "snake.h"
#include "win32_platform.h"

void SnakeBody::draw(u32 x, u32 y) {
	drawRect(x * 40, y * 40, x * 40 + 40, y * 40 + 40, 0x00ff22);
}

void Apple::draw(u32 x, u32 y) {
	drawRect(x * 40, y * 40, x * 40 + 40, y * 40 + 40, 0xff0000);
}

Node::Node(){
	segment = new SnakeBody();
	next = nullptr;
}

//list starts at tail and moves toward the head
SnakeList::SnakeList() {
	head = new Node();
	tail = new Node();
	tail->next = new Node();
	tail->next->next = head;
}

void SnakeBody::drawEyes(int direction) {
	switch (direction) {
	case LEFT:
		drawRect(x * 40+5, y * 40+8, x * 40+11, y * 40+14, 0xfb0000);
		drawRect(x * 40+5, y * 40+26, x * 40+11, y * 40+32, 0xfb0000);
		break;
	case RIGHT:
		drawRect(x * 40 + 29, y * 40 + 8, x * 40 + 35, y * 40 + 14, 0xfb0000);
		drawRect(x * 40 + 29, y * 40 + 26, x * 40 + 35, y * 40 + 32, 0xfb0000);
		break;
	case UP:
		drawRect(x * 40 + 8, y * 40 + 29, x * 40 + 14, y * 40 + 35, 0xfb0000);
		drawRect(x * 40 + 26, y * 40 + 29, x * 40 + 32, y * 40 + 35, 0xfb0000);
		break;
	case DOWN:
		drawRect(x * 40 + 8, y * 40 + 5, x * 40 + 14, y * 40 + 11, 0xfb0000);
		drawRect(x * 40 + 26, y * 40 + 5, x * 40 + 32, y * 40 + 11, 0xfb0000);
		break;
	}
}