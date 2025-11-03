#include "win32_platform.h"
#include "utility.h"
#include "renderer.h"

void clearScreen(u32 color) {
	u32* pixel = (u32*)render_state.memory;
	for (int y = 0; y < render_state.height; y++) {
		for (int x = 0; x < render_state.width; x++) {
			*pixel++ = color;
		}
	}
}

void drawRect(int x0, int y0, int x1, int y1, u32 color) {
	// Clamp the coordinates to ensure they are within bounds
	x0 = clamp(0, x0, render_state.width);
	x1 = clamp(0, x1, render_state.width);
	y0 = clamp(0, y0, render_state.height);
	y1 = clamp(0, y1, render_state.height);

	// Loop from bottom-left (x0, y1) to top-right (x1, y0)
	for (int y = y1 - 1; y >= y0; y--) {  // Start at y1 and go upwards
		u32* pixel = (u32*)render_state.memory + x0 + y * render_state.width;
		for (int x = x0; x < x1; x++) {
			*pixel++ = color;  // Set pixel color
		}
	}
}
