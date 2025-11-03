#include <windows.h>
#include <string>

#include "simulator.h"
#include "snake.h"
#include "renderer.h"
#include "utility.h"
#include "win32_platform.h"

#include <thread>  // Include thread library
#include <atomic>  // Use atomic for thread safety

std::atomic<bool> running = true; // Make running atomic to prevent race conditions
bool lost = false;
int snakeDirection = RIGHT;
int oldDirection = RIGHT;
int score = 0;
bool inMenu = true;


Render_State render_state;

LRESULT CALLBACK window_callback(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	LRESULT result = 0;
	switch (uMsg) {
	case WM_CLOSE:
	case WM_DESTROY: {
		running = false;
	}break;

	case WM_SIZE: {
		RECT rect;
		GetClientRect(hwnd, &rect);
		render_state.width = rect.right - rect.left;
		render_state.height = rect.bottom - rect.top;

		int size = render_state.width * render_state.height * sizeof(unsigned int);

		if (render_state.memory) { VirtualFree(render_state.memory, 0, MEM_RELEASE); }
		render_state.memory = VirtualAlloc(0, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

		render_state.bitmap_info.bmiHeader.biSize = sizeof(render_state.bitmap_info.bmiHeader);
		render_state.bitmap_info.bmiHeader.biWidth = render_state.width;
		render_state.bitmap_info.bmiHeader.biHeight = render_state.height;
		render_state.bitmap_info.bmiHeader.biPlanes = 1;
		render_state.bitmap_info.bmiHeader.biBitCount = 32;
		render_state.bitmap_info.bmiHeader.biCompression = BI_RGB;
		
	} break;
	case WM_KEYDOWN: {
		switch (wParam) {
		case 'W':
		case VK_UP:
			if (oldDirection != DOWN) snakeDirection = UP;
			break;
		case 'S':
		case VK_DOWN:
			if (oldDirection != UP) snakeDirection = DOWN;
			break;
		case 'A':
		case VK_LEFT:
			if (oldDirection != RIGHT) snakeDirection = LEFT;
			break;
		case 'D':
		case VK_RIGHT:
			if (oldDirection != LEFT) snakeDirection = RIGHT;
			break;
		case 'R':
			if (inMenu) {
				resetGame();
				snakeDirection = RIGHT;
				oldDirection = RIGHT;
				inMenu = false;
			}
			break;
		}
	} break;


	default: {
		result = DefWindowProc(hwnd, uMsg, wParam, lParam);
	}
	}
	return result;
}


void drawTextMessage(HDC hdc, int x, int y, const char* message, int r, int g, int b, int size) {
	// Create a font with a larger size
	HFONT hFont = CreateFont(
		size,  // Font height (adjust this to increase/decrease size)
		0,   // Font width (0 means it's calculated automatically based on height)
		0,   // Angle of rotation
		0,   // Orientation angle
		FW_REGULAR,  // Font weight (normal)
		FALSE,  // Italic
		FALSE,  // Underline
		FALSE,  // Strikeout
		ANSI_CHARSET,  // Character set
		OUT_DEFAULT_PRECIS,  // Output precision
		CLIP_DEFAULT_PRECIS,  // Clipping precision
		DEFAULT_QUALITY,  // Font quality
		DEFAULT_PITCH,  // Pitch
		"Arial"  // Font name (you can use another font)
	);

	// Select the new font into the device context
	HFONT oldFont = (HFONT)SelectObject(hdc, hFont);

	// Set the text color and background mode
	SetTextColor(hdc, RGB(r, g, b));
	SetBkMode(hdc, OPAQUE);
	SetBkColor(hdc, 0x000000);

	RECT rect;
	rect.left = x;
	rect.top = y;
	rect.right = x + 500;  // Set the right boundary for the text (adjust as needed)
	rect.bottom = y + 100; // Set the bottom boundary for the text (adjust as needed)

	// Draw the text with word wrapping, no clipping, and centered text
	DrawTextA(hdc, message, -1, &rect, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);

	// Clean up: Select the old font back into the device context and delete the new font
	SelectObject(hdc, oldFont);
	DeleteObject(hFont);
}


void gameLoop(HWND window, HDC hdc) {
	// Setup game
	initializeSnake();
	spawnApple();

	StretchDIBits(hdc, 0, 0, render_state.width, render_state.height, 0, 0, render_state.width, render_state.height, render_state.memory, &render_state.bitmap_info, DIB_RGB_COLORS, SRCCOPY);

	while (running) {
		// Read input
		int checks = 6;
		for (int i = 0; i < checks; i++) {
			Sleep(60 / checks);
		}

		if (!inMenu) {
			if (!lost) {
				moveSnake(snakeDirection);
				oldDirection = snakeDirection;
			}

			if (!lost) {
				clearScreen(0x000000);
				drawBoard();
				snakeList->head->segment->drawEyes(snakeDirection);
			}
		}
		else {
			if (lost) {
				drawTextMessage(hdc, render_state.width / 2 - 120, render_state.height / 2 - 240, "Game Over!", 255, 79, 0, 50);
				drawTextMessage(hdc, render_state.width / 2 - 45, render_state.height / 2 - 80, "Score:", 255, 168, 0, 36);
				std::string str = std::to_string(score);
				const char* cstr = str.c_str();
				drawTextMessage(hdc, render_state.width / 2 - 10, render_state.height / 2, cstr, 0, 231, 255, 36);
				drawTextMessage(hdc, render_state.width / 2 - 130, render_state.height / 2 + 200, "Press R to restart", 255, 168, 0, 36);
			}
			else {
				drawTextMessage(hdc, render_state.width / 2 - 190, render_state.height / 2 - 280, "Welcome to Snake!", 22, 239, 0, 50);
				drawTextMessage(hdc, render_state.width / 2 - 240, render_state.height / 2 - 80, "Use WASD or arrow keys to move", 255, 168, 0, 36);
				drawTextMessage(hdc, render_state.width / 2 - 110, render_state.height / 2 + 140, "Press R to start", 255, 168, 0, 36);
			}
		}

		if (!inMenu && !lost) {
			StretchDIBits(hdc, 0, 0, render_state.width, render_state.height, 0, 0, render_state.width, render_state.height, render_state.memory, &render_state.bitmap_info, DIB_RGB_COLORS, SRCCOPY);
		}
	}
}


int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
	// Create window class
	WNDCLASS window_class = { 0 };
	window_class.style = CS_HREDRAW | CS_VREDRAW;
	window_class.lpszClassName = "Game Window Class";
	window_class.lpfnWndProc = window_callback;

	// Register class
	RegisterClass(&window_class);

	// Define client area size
	int clientWidth = GAME_WIDTH * 40;
	int clientHeight = GAME_HEIGHT * 40;

	RECT rect = { 0, 0, clientWidth, clientHeight };

	AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	HWND window = CreateWindow(
		window_class.lpszClassName,
		"Snake by Cole Propach",
		WS_OVERLAPPEDWINDOW | WS_VISIBLE,
		(screenWidth - clientWidth) / 2, (screenHeight - clientHeight) / 2,
		rect.right - rect.left,
		rect.bottom - rect.top,
		nullptr, nullptr,
		hInstance,
		nullptr
	);

	// Remove resizability
	LONG style = GetWindowLong(window, GWL_STYLE);
	style &= ~WS_SIZEBOX;
	style &= ~WS_MAXIMIZEBOX;
	SetWindowLong(window, GWL_STYLE, style);

	ShowWindow(window, nShowCmd);
	UpdateWindow(window);

	HDC hdc = GetDC(window);

	// Start the game loop in a separate thread
	std::thread gameThread(gameLoop, window, hdc);

	// Process Windows messages in the main thread
	MSG message;
	while (running) {
		while (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) {
			TranslateMessage(&message);
			DispatchMessage(&message);
		}
	}

	// Wait for the game thread to finish before exiting
	gameThread.join();

	return 0;
}
