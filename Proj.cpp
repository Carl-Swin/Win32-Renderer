#include "GameTime.h"

proj::proj(unsigned int FrameRate, HINSTANCE instance, const char WINDOW_HEADER[]) :
	winData(FrameRate, instance, WINDOW_HEADER), 
	ScaleType(0), 
	VertexIndex(0)
{}

proj::~proj() 
{
	while (Shapes) {
		object * TEMP = Shapes->Next;
		delete[] Shapes->Vert;
		delete Shapes;
		Shapes = TEMP;
	}
}

void proj::Viewport(uint32_t StartPixel_X, uint32_t StartPixel_Y, uint32_t Width, uint32_t Height) 
{
	StartWidth = StartPixel_X;
	StartHeight = StartPixel_Y;
	ViewportWidth = Width + StartPixel_X;
	ViewportHeight = Height + StartPixel_Y;
	
	return;
}
char proj::scale_2D(double Left, double Right, double Top, double Bottom) 
{
        if (ScaleType != 1 && ScaleType != 0) return ScaleType;
        if (Right == Left || Top == Bottom) return -1;

        double scale;

        ScaleType = 1;

        Xstart = Left;
        Ystart = Bottom;
        Xend = Right;
        Yend = Top;

        scale = ((double) (ViewportWidth - StartWidth)) / (Right - Left);
	Xscale = (scale < 0.0) ? (-1 * scale) : scale;
        scale = ((double) (ViewportHeight - StartHeight)) / (Top - Bottom);
	Yscale = (scale < 0.0) ? (-1 * scale) : scale;
	
	//printf("%lf\t%lf\n", Xscale, Yscale);
	
	Xsign = (Xend < Xstart) ? -1 : 1;
	Ysign = (Yend < Ystart) ? -1 : 1;
	Zsign = (Zend < Zstart) ? -1 : 1;

        Zstart = 0.0;
        Zend = 0.0;
        Zscale = 0.0;

        return ScaleType;
}

int proj::build_prism(const uint64_t NumOfVertices, bool Texture, uint32_t PrismColor) 
{
        object * TEMP = Shapes;
        Shapes = new object;
        Shapes->Vert = new vertex[NumOfVertices];
        Shapes->Next = TEMP;

        Shapes->Vertices = NumOfVertices;
        if (!Texture) {
                if (PrismColor == ALMOST_BLACK_HEX) Shapes->Color = BLACK_HEX;
                else if (PrismColor == ALMOST_WHITE_HEX) Shapes->Color = WHITE_HEX;
                else Shapes->Color = PrismColor;

        }
        else Shapes->Color = ALMOST_WHITE_HEX;

        return 0;
}
int proj::vertex_coord(double Xpos, double Ypos, double Zpos) 
{
        if (VertexIndex == Shapes->Vertices) return -1;

        Shapes->Vert[VertexIndex].Xpos = Xpos;
        Shapes->Vert[VertexIndex].Ypos = Ypos;
        Shapes->Vert[VertexIndex].Zpos = Zpos;

        ++VertexIndex;

        return 0;
}

int proj::end_prism() 
{
        VertexIndex = 0;

        for (uint64_t i = 0; i < Shapes->Vertices; ++i) {
                uint64_t j;
                j = (i == Shapes->Vertices - 1) ? 0 : i + 1;

                if (Shapes->LeftRight[0] > Shapes->Vert[i].Xpos) Shapes->LeftRight[0] = Shapes->Vert[i].Xpos;
                if (Shapes->LeftRight[1] < Shapes->Vert[i].Xpos) Shapes->LeftRight[1] = Shapes->Vert[i].Xpos;

                if (Shapes->LowHigh[0] > Shapes->Vert[i].Ypos) Shapes->LowHigh[0] = Shapes->Vert[i].Ypos;
                if (Shapes->LowHigh[1] < Shapes->Vert[i].Ypos) Shapes->LowHigh[1] = Shapes->Vert[i].Ypos;

                Shapes->Clockwise += 
			(Shapes->Vert[j].Xpos - Shapes->Vert[i].Xpos) * 
			(Shapes->Vert[j].Ypos + Shapes->Vert[i].Ypos);
        }

        //printf("%lf\t%lf\n", Shapes->LowHigh[0], Shapes->LowHigh[1]);
        //printf("%lf\t%lf\n", Shapes->LeftRight[0], Shapes->LeftRight[1]);

        //Shapes->LowHigh[0] = ((Shapes->LowHigh[0] - Ystart) * Yscale) + StartHeight;
        //Shapes->LowHigh[1] = ((Shapes->LowHigh[1] - Ystart) * Yscale) + StartHeight;

        return 0;
}

// The point values need to be pre-scaled to the resolution of the window (pixel values)
int proj::bres_line(uint64_t x_0, uint64_t y_0, uint64_t x_1, uint64_t y_1, uint32_t Color)
{
	uint64_t i, Temp, Iterate;

	int64_t Dec;
	int64_t Sign = 1;
        int64_t dx = (x_1 - x_0);
	int64_t dy = (y_1 - y_0);


	//if (dx && (dy/dx > -1) && (dy/dx < 1)) {
	if ( ((dx > 0) && (dy > -dx) && (dy < dx)) || ((dx < 0) && (dy < -dx) && (dy > dx)) ) {
		if (x_0 > x_1) {
			Temp = x_0;
			x_0 = x_1; x_1 = Temp;
			Temp = y_0;
			y_0 = y_1; y_1 = Temp;
		}

		dx = (x_1 - x_0);
		dy = (y_1 - y_0);

		/*
		Sign = (dy < 0) ? -1 : 1;
		dy *= Sign;
		/*/
		if (dy < 0) {
			dy = (~dy) + 1;
			Sign = -1;
		}
		//*/

		if (dx != 0) {
			Iterate = y_0;
			Dec = (dy + dy) - dx;

			for (i = 0; i < dx + 1; ++i) {
				if ( in_width(x_0 + i) && in_height(window_height() - Iterate) ) {
					feed_memory(x_0 + i, window_height() - Iterate, Color);
				}

				if (Dec >= 0) {
					Iterate += Sign;
					Dec -= (dx + dx);
				}
				Dec += (dy + dy);
			}
		}
	}
	else {
		if (y_0 > y_1) {
			Temp = x_0;
			x_0 = x_1; x_1 = Temp;
			Temp = y_0;
			y_0 = y_1; y_1 = Temp;
		}

		dx = (x_1 - x_0);
		dy = (y_1 - y_0);

		/*
		Sign = (dx < 0) ? -1 : 1;
		dx *= Sign;
		/*/
		if (dx < 0) {
			dx = (~dx) + 1;
			Sign = -1;
		}
		//*/

		if (dy != 0) {
			Iterate = x_0;
			Dec = (dx + dx) - dy;

			for (i = 0; i < dy + 1; ++i) {
				if ( in_width(Iterate) && in_height(window_height() - y_0 - i) ) {
					feed_memory(Iterate, window_height() - y_0 - i, Color);
				}

				if (Dec >= 0) {
					Iterate += Sign;
					Dec -= (dy + dy);
				}
				Dec += (dx + dx);
			}
		}
	}

	return 0;
}



bool proj::in_width(double Xpos)
{
	if (Xpos >= StartWidth && Xpos < ViewportWidth) return true;
	return false;
}
bool proj::in_height(double Ypos)
{
	if (Ypos >= StartHeight && Ypos < ViewportHeight) return true;
	return false;
}
