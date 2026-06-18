#include "GameTime.h"

winData::winData(unsigned int FrameRate, HINSTANCE instance, const char WINDOW_HEADER[]) 
{
	window_class = {0}; 

	FrameTime = 1000.0/((double) FrameRate);
	FrameFlag = false;
	FrameCount = 0;
	FrameCountFlag = false;

	IsRunning = 1;

	window_class.lpfnWndProc = WindowProc;
	window_class.hInstance = instance;
	window_class.lpszClassName = WINDOW_HEADER;
	window_class.hCursor = LoadCursor(0, IDC_CROSS);

	RegisterClass(&(window_class));

	window = CreateWindowEx(0, 
			WINDOW_HEADER, // class name
			WINDOW_HEADER, 
			WS_OVERLAPPEDWINDOW|WS_VISIBLE, 
			CW_USEDEFAULT, 
			CW_USEDEFAULT, 
			1280,		// width
			720 - 3, 	// height
			0, 0, 
			instance, 0);
	GetClientRect(window, &rect);

	bitmap_info.bmiHeader.biSize = sizeof(bitmap_info.bmiHeader);
	bitmap_info.bmiHeader.biWidth = rect.right - rect.left;
	bitmap_info.bmiHeader.biHeight = rect.bottom - rect.top;
	bitmap_info.bmiHeader.biPlanes = 1;
	bitmap_info.bmiHeader.biBitCount = 32;
	bitmap_info.bmiHeader.biCompression = BI_RGB;

	pixel_memory = VirtualAlloc(0, 
			(bitmap_info.bmiHeader.biWidth) * (bitmap_info.bmiHeader.biHeight) * sizeof(unsigned int), 
			MEM_RESERVE|MEM_COMMIT, 
			PAGE_READWRITE);

	hdc = GetDC(window);
/*
	FrameThread = CreateThread(
			NULL, 0,
			static_frame_thread,
			(void *) this, 0, 
			&FrameThreadID);

	InputThread = CreateThread(
			NULL, 0,
			static_input_thread,
			(void *) this, 0, 
			&InputThreadID);
*/
}

winData::~winData() 
{
	//CloseHandle(FrameThread);
	//CloseHandle(InputThread);

	VirtualFree(pixel_memory, 
		(bitmap_info.bmiHeader.biWidth) * (bitmap_info.bmiHeader.biHeight) * sizeof(unsigned int), 
		MEM_DECOMMIT);
}

//look up - ON_IDLE

LRESULT CALLBACK WindowProc(HWND hwnd, unsigned int message, WPARAM wParam, LPARAM lParam) 
{
	LRESULT result = 0;
	switch(message) {
		case WM_CREATE: // For the Application Icon
		{
			HINSTANCE hInstance = ((LPCREATESTRUCT)lParam)->hInstance;
			HICON hIcon = LoadIcon(hInstance, MAKEINTRESOURCE (IDI_ICON1));
			if (hIcon != 0) SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
			break;
		}
		case WM_CLOSE:
		{
			DestroyWindow(hwnd);
			break;
		}
		case WM_QUIT:
		case WM_DESTROY:
		{
			PostQuitMessage(0);
			break;
		}
		case WM_MBUTTONDOWN:
		//case 257:
		{
			if (GetWindowLongPtr(hwnd, GWL_STYLE) & WS_POPUP)
			{
				SetWindowLongPtr(hwnd, GWL_STYLE, WS_VISIBLE | WS_OVERLAPPEDWINDOW);
				SetWindowPos(hwnd, NULL, 0, 0, 426, 240, SWP_FRAMECHANGED);
			}
			else 
			{ //show full-screen
				unsigned int w = GetSystemMetrics(SM_CXSCREEN);
				unsigned int h = GetSystemMetrics(SM_CYSCREEN);
				SetWindowLongPtr(hwnd, GWL_STYLE, WS_VISIBLE | WS_POPUP);
				SetWindowPos(hwnd, HWND_TOP, 0, 0, w, h, SWP_FRAMECHANGED);
			}
		}
		default:
		{
			result = DefWindowProc(hwnd, message, wParam, lParam);
			break;
		}
	}

	return result;
}



void winData::stretch_refresh(MSG * message) 
{
	dynamic_sizing();
	
	while (PeekMessage(message, window, 0, 0, PM_REMOVE)) {
		TranslateMessage(message);
		DispatchMessage(message);
	}
	
	StretchDIBits(hdc, 
		0, 0, 
		window_width(), 
		window_height(), 
		0, 0, 
		window_width(), 
		window_height(),
		pixel_memory, 
		&(bitmap_info), 
		0, SRCCOPY); 

	//clear_screen();
	
	if (!IsWindow(window)) IsRunning = 0;
	//if ( ((clock() % 1000) % (int)FrameTime) > (((int)FrameTime % 1000) / 2) ) FrameFlag = false;
	//if ((clock() % 1000) >= 700) FrameCountFlag = false; 

	return;
}

bool winData::feed_memory(uint32_t PixelX, uint32_t PixelY, uint32_t Color) 
{
	if (PixelX >= window_width() || PixelX < 0) return false;
	if (PixelY >= window_height() || PixelY < 0) return false;
	
	uint32_t * Pixel = (uint32_t *)pixel_memory;
	Pixel += (PixelY * (uint32_t) window_width()) + PixelX;
	*Pixel = Color;

	return true;
}

uint32_t winData::check_memory(uint32_t PixelX, uint32_t PixelY) 
{
	if (PixelX >= window_width() || PixelX < 0) return ALMOST_BLACK_HEX;
	if (PixelY >= window_height() || PixelY < 0) return ALMOST_BLACK_HEX;
	
	uint32_t * pixel = (uint32_t *)pixel_memory;
	pixel += (PixelY * (uint32_t) window_width()) + PixelX;
	
	return *pixel;
}



char winData::check_running() { return IsRunning; }
uint32_t winData::window_width() { return (uint32_t) bitmap_info.bmiHeader.biWidth; }
uint32_t winData::window_height() { return (uint32_t) bitmap_info.bmiHeader.biHeight; }



bool winData::dynamic_sizing() {
	LONG NEW_width = 0;
	LONG NEW_height = 0;

	GetClientRect(window, &rect);
	
	NEW_width = rect.right - rect.left;
	NEW_height = rect.bottom - rect.top;

	if (NEW_width < 1) NEW_width = 1;
	if (NEW_height < 1) NEW_height = 1;

	if ((bitmap_info.bmiHeader.biWidth) == NEW_width && (bitmap_info.bmiHeader.biHeight) == NEW_height) 
		return 0;

	VirtualFree(pixel_memory, 
		(bitmap_info.bmiHeader.biWidth) * (bitmap_info.bmiHeader.biHeight) * sizeof(unsigned int), 
		MEM_DECOMMIT);
	
	pixel_memory = VirtualAlloc(0, 
			NEW_width * NEW_height * sizeof(unsigned int), 
			MEM_RESERVE|MEM_COMMIT, 
			PAGE_READWRITE);

	bitmap_info.bmiHeader.biWidth = NEW_width;
	bitmap_info.bmiHeader.biHeight = NEW_height;

	return 1;
}

bool winData::clear_screen() {
	for (unsigned int j = 0; j < window_height(); ++j) {
		for (unsigned int i = 0; i < window_width(); ++i) {
			uint32_t * pixel = (uint32_t *)pixel_memory;
			pixel += (j * (uint32_t) window_width()) + i;
			*pixel = BLACK_HEX;
		}
	}

	return true;
}

// THREADS ---------------------------------------------------------------------------

DWORD WINAPI winData::static_frame_thread(LPVOID Param) {
	winData * ThisHandler = (winData *) Param;
	//printf("Running in frame thread: %d\n", FrameThreadID);
	return ThisHandler->frame_thread();
}
DWORD winData::frame_thread() {
	int FrameTimeLimit = (((int)FrameTime % 1000) / 2);

	while (check_running()) {
		if (within_frame()) {
			//framerate_test();

			StretchDIBits(hdc, 
				0, 0, 
				window_width(), 
				window_height(), 
				0, 0, 
				window_width(), 
				window_height(),
				pixel_memory, 
				&(bitmap_info), 
				0, SRCCOPY); 
		}

		if ( ((clock() % 1000) % (int)FrameTime) > FrameTimeLimit ) FrameFlag = false;
		if ( (clock() % 1000) > 500 ) FrameCountFlag = false; 
	}

	return 0;
}

bool winData::within_frame() {
	/*
	int TIDEN;
	if ( (TIDEN = ((clock() % 1000) % (int)FrameTime)) < (((int)FrameTime % 1000) / 2) && !FrameFlag ) { 
		++FrameCount; 
		printf("%d - in\n", TIDEN);
		return FrameFlag = true; 
	}
	printf("%d\n", TIDEN);

	return false; 
	*/

	
	if (!FrameCountFlag && (clock() % 1000) < 500) {
		//printf("fps: %u\n", FrameCount);
		FrameCount = 0;
		FrameCountFlag = true;
	}
	
	if ( !FrameFlag && ((clock() % 1000) % (int)FrameTime) < (((int)FrameTime % 1000) / 2) ) { 
		++FrameCount; 
		return FrameFlag = true; 
	}

	return false; 
}



DWORD WINAPI winData::static_input_thread(LPVOID Param) {
	winData * ThisHandler = (winData *) Param;
	//printf("Running in input thread: %d\n", InputThreadID);
	return ThisHandler->input_thread();
}
DWORD winData::input_thread() {
	while (check_running()) {

	}

	return 0;
}
