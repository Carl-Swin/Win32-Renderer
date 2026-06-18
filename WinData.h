#pragma once
//#pragma GCC diagnostic ignored "-Wunused-variable"

LRESULT CALLBACK WindowProc(HWND hwnd, unsigned int message, WPARAM wParam, LPARAM lParam);

class winData {
public:
	winData(unsigned int FrameRate, HINSTANCE instance, const char WINDOW_HEADER[]);
	void stretch_refresh(MSG * message);

	char check_running();
	uint32_t window_width();
	uint32_t window_height();

	~winData();

protected:
	bool feed_memory(uint32_t PixelX, uint32_t PixelY, uint32_t Color);
	uint32_t check_memory(uint32_t PixelX, uint32_t PixelY);

	void * pixel_memory = nullptr;

private:
	bool dynamic_sizing();
	bool clear_screen();

	// Thread to manage framerate
	static DWORD WINAPI static_frame_thread(LPVOID Param);
	DWORD frame_thread();
	HANDLE FrameThread;
	DWORD FrameThreadID;

	bool within_frame();
	double FrameTime;
	bool FrameFlag;
	unsigned int FrameCount;
	bool FrameCountFlag;


	// Thread to manage input
	static DWORD WINAPI static_input_thread(LPVOID Param);
	DWORD input_thread();
	HANDLE InputThread;
	DWORD InputThreadID;


	// Window and Pixel Variables
	WNDCLASS window_class;
	HWND window;
	RECT rect;
	BITMAPINFO bitmap_info;
	HDC hdc;
	
	char IsRunning;
};
