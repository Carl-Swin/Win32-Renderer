#pragma once

struct vertex {
	double Xpos;
	double Ypos;
	double Zpos;

	bool Skip = false;
};

struct object {
	vertex * Vert;

	uint64_t Vertices;
	bool Texture = false;
	uint32_t Color = 0x0;

	int64_t Clockwise = 0; // +: clockwise || 0: line || -: counter-cw
	double LowHigh[2] = {DBL_MAX, -DBL_MAX};
	double LeftRight[2] = {DBL_MAX, -DBL_MAX};

	struct object * Next = nullptr;
};



class proj : public winData {
public:
	proj();
	proj(unsigned int FrameRate, HINSTANCE instance, const char WINDOW_HEADER[]);
	~proj();

	void Viewport(uint32_t StartPixel_X, uint32_t StartPixel_Y, uint32_t Width, uint32_t Height);
	char scale_2D(double Left, double Right, double Top, double Bottom);

	int build_prism(const uint64_t NumOfVertices, bool Texture, uint32_t PrismColor);
	int vertex_coord(double Xpos, double Ypos, double Zpos);
	int end_prism();

	int bres_line(uint64_t x_0, uint64_t y_0, uint64_t x_1, uint64_t y_1, uint32_t Color);

	// Dev test functions
	void boarder_test();
	void scale_test();
	void outline_test(uint64_t Vindex);
	void bres_test(uint64_t Vindex);
	void first_tri_test(uint64_t Index);

private:
	// functions used in shape_test to not draw outside of the viewport
	bool in_width(double Xpos);
	bool in_height(double Ypos);
	bool viewport_perimeter(winData & WindowData);

	// 1-2D : 2-Ortho : 3-Persp (convert this into different classes instead of all in class proj)
	char ScaleType;

	// viewport dimensions
	uint32_t StartWidth;
	uint32_t StartHeight;
	uint32_t ViewportWidth;
	uint32_t ViewportHeight;

	// scale-based start and end coordinates
	double Xstart;
	double Ystart;
	double Zstart;
	double Xend;
	double Yend;
	double Zend;

	double Xsign;
	double Ysign;
	double Zsign;

	// pixel distance between coordinates (were unsigned before doubled)
	double Xscale;
	double Yscale;
	double Zscale;

	uint64_t VertexIndex;
	object * Shapes = nullptr;
};
