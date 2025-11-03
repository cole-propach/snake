#ifndef PLATFORM_H
#define PLATFORM_H

#include <windows.h>

#define GAME_WIDTH 21
#define GAME_HEIGHT 21

struct Render_State {
	void* memory;
	int width;
	int height;
	BITMAPINFO bitmap_info;
};
extern Render_State render_state;

enum Direction {
	UP,
	DOWN,
	LEFT,
	RIGHT
};

extern bool lost;
extern bool inMenu;
extern int score;

#endif
