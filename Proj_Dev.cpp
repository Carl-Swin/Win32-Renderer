#include "GameTime.h"

void proj::boarder_test()
{
	for (int i = 0; i < (ViewportHeight - StartHeight); ++i) {
		if (!(i % 10)) {
			feed_memory(
				StartWidth,
				StartHeight + i,
				0xa00000);
			feed_memory(
				ViewportWidth - 1,
				StartHeight + i,
				0xa00000);
		}
	}
	for (int i = 0; i < (ViewportWidth - StartWidth); ++i) {
		if (!(i % 10)) {
			feed_memory(
				StartWidth + i,
				StartHeight,
				0xa00000);
			feed_memory(
				StartWidth + i,
				ViewportHeight - 1,
				0xa00000);
		}
	}
}

void proj::scale_test() 
{
        uint32_t colour;
	
	double XLoopStart = (Xend < Xstart) ? Xstart * -1 : Xstart;
	double XLoopEnd = (Xend < Xstart) ? (Xend - 1) * -1 : Xend + 1;
	double YLoopStart = (Yend < Ystart) ? Ystart * -1 : Ystart;
	double YLoopEnd = (Yend < Ystart) ? (Yend - 1) * -1 : Yend + 1;

        for (double j = YLoopStart; j < YLoopEnd; ++j) {
                for (double i = XLoopStart; i < XLoopEnd; ++i) {
                        (!i || !j) ? colour = 0xffff00 : colour = 0x006000;
                        feed_memory(
				((i - XLoopStart) * Xscale) + StartWidth,
                                ((j - YLoopStart) * Yscale) + StartHeight,
                                colour);
                }
        }
	
	/*
	for (double j = Ystart; j < (Yend + 1); ++j) {
		for (double i = Xstart; i < (Xend + 1); ++i) {
			(!i || !j) ? colour = 0xffff00 : colour = 0x004000;
			feed_memory(
				((i - Xstart) * Xscale) + StartWidth, 
				((j - Ystart) * Yscale) + StartHeight, 
					colour);
		}
	}
	*/
        return;
}

void proj::outline_test(uint64_t Vindex) 
{
        uint64_t V_i = Vindex;
        uint64_t V_f = Vindex + 1;

        if (V_f == Shapes->Vertices) V_f = 0;

	//double x_s = (Xend < Xstart) ? -1 : 1;
	//double y_s = (Yend < Ystart) ? -1 : 1;

        double dx = ((Shapes->Vert[V_f].Xpos) - (Shapes->Vert[V_i].Xpos)) * Xscale;
        double dy = ((Shapes->Vert[V_f].Ypos) - (Shapes->Vert[V_i].Ypos)) * Yscale;
        double x_i = ((Shapes->Vert[V_i].Xpos - Xstart) * Xscale * Xsign) + StartWidth;
        double y_i = ((Shapes->Vert[V_i].Ypos - Ystart) * Yscale * Ysign) + StartHeight;

        double i = 0;
        double n = 0;

	double Xpos = 0;
	double Ypos = 0;
	double Slope = 0;



	if ((dy/dx > -1.0) && (dy/dx < 1.0)) {
        	n = dx;
		Slope = (dy * Ysign)/dx;
		if (dx < 0) { i = n; n = 0; }

		for (i; i < n; ++i) {
			if ( in_width(Xpos = x_i + (i * Xsign)) && in_height(Ypos = y_i + (i * Slope)) ) {
				feed_memory(Xpos, Ypos, Shapes->Color);
			}
                }
	}
	else {
        	n = dy;
		Slope = (dx * Xsign)/dy;
		if (dy < 0) { i = n; n = 0; }

	        for (i; i < n; ++i) {
			if ( in_width(Xpos = x_i + (i * Slope)) && in_height(Ypos = y_i + (i * Ysign)) ) {
				feed_memory(Xpos, Ypos, Shapes->Color);
			}
		}
	}

        if (V_f != V_i + 1) return;
        outline_test(V_i + 1);
	if (Shapes->Vertices < 3) return;

        return;
}

void proj::bres_test(uint64_t Vindex) 
{
	if (Shapes->Vertices < 2) return;


	uint64_t Temp;
	uint64_t i, Iterate;
        uint64_t V_i, V_f;
	uint64_t x_0, y_0, x_1, y_1;

        int64_t dx, dy;
	int64_t Dec, Sign;

	for (V_i = Vindex; V_i < Shapes->Vertices; ++V_i) {
        	V_f = V_i + 1;
        	if (V_f == Shapes->Vertices) V_f = 0;


		x_0 = (uint64_t) ( ((Shapes->Vert[V_i].Xpos - Xstart) * Xscale * Xsign) + StartWidth );
		y_0 = (uint64_t) ( window_height() - (((Shapes->Vert[V_i].Ypos - Ystart) * Yscale * Ysign) + StartHeight) );
		x_1 = (uint64_t) ( ((Shapes->Vert[V_f].Xpos - Xstart) * Xscale * Xsign) + StartWidth );
		y_1 = (uint64_t) ( window_height() - (((Shapes->Vert[V_f].Ypos - Ystart) * Yscale * Ysign) + StartHeight) );

		dx = (x_1 - x_0);
		dy = (y_1 - y_0);

		Sign = 1;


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

			//Sign = (dy < 0) ? -1 : 1;
			//dy *= Sign;
			if (dy < 0) {
				dy = (~dy) + 1;
				Sign = -1;
			}

			if (dx != 0) {
				Iterate = y_0;
				Dec = (dy + dy) - dx;

				for (i = 0; i < dx + 1; ++i) {
					if ( in_width(x_0 + i) && in_height(window_height() - Iterate) ) {
						feed_memory(x_0 + i, window_height() - Iterate, Shapes->Color);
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

			//Sign = (dx < 0) ? -1 : 1;
			//dx *= Sign;
			if (dx < 0) {
				dx = (~dx) + 1;
				Sign = -1;
			}

			if (dy != 0) {
				Iterate = x_0;
				Dec = (dx + dx) - dy;

				for (i = 0; i < dy + 1; ++i) {
					if ( in_width(Iterate) && in_height(window_height() - y_0 - i) ) {
						feed_memory(Iterate, window_height() - y_0 - i, Shapes->Color);
					}

					if (Dec >= 0) {
						Iterate += Sign;
						Dec -= (dy + dy);
					}
					Dec += (dx + dx);
				}
			}
		}
	}

        return;
}

void proj::first_tri_test(uint64_t Index)
{
	//*
        uint64_t V_i = Index % 18;
        uint64_t V_m = (Index + 1) % 18;
        uint64_t V_f = (Index + 2) % 18;
	/*/
        uint64_t V_i = 6;
        uint64_t V_m = 7;
        uint64_t V_f = 13;
	//*/
	

	uint64_t InitP[2] = {
		(uint64_t)( ((Shapes->Vert[V_i].Xpos-Xstart)*Xscale*Xsign)+StartWidth ),
		(uint64_t)( window_height()-( ((Shapes->Vert[V_i].Ypos-Ystart)*Yscale*Ysign)+StartHeight ) )
	};
	uint64_t MidP[2] = {
		(uint64_t)( ((Shapes->Vert[V_m].Xpos-Xstart)*Xscale*Xsign)+StartWidth ), 
		(uint64_t)( window_height() - ( ((Shapes->Vert[V_m].Ypos-Ystart)*Yscale*Ysign)+StartHeight ) )
	};
	uint64_t FinP[2] = {
		(uint64_t)( ((Shapes->Vert[V_f].Xpos-Xstart)*Xscale*Xsign)+StartWidth ),
		(uint64_t)( window_height() - ( ((Shapes->Vert[V_f].Ypos-Ystart)*Yscale*Ysign)+StartHeight ) )
	};

	
	uint64_t i, Temp, Iterate;

	int64_t Dec;
	int64_t Sign = 1;
        int64_t dx = (InitP[0] - FinP[0]);
	int64_t dy = (InitP[1] - FinP[1]);

	//if (dx && (dy/dx > -1) && (dy/dx < 1)) {
	if ( ((dx > 0) && (dy > -dx) && (dy < dx)) || ((dx < 0) && (dy < -dx) && (dy > dx)) ) {
		if (InitP[0] > FinP[0]) {
			Temp = InitP[0];
			InitP[0] = FinP[0]; FinP[0] = Temp;
			Temp = InitP[1];
			InitP[1] = FinP[1]; FinP[1] = Temp;
		}

		dx = (FinP[0] - InitP[0]);
		dy = (FinP[1] - InitP[1]);

		//Sign = (dy < 0) ? -1 : 1;
		//dy *= Sign;
		if (dy < 0) {
			dy = (~dy) + 1;
			Sign = -1;
		}

		if (dx != 0) {
			Iterate = InitP[1];
			Dec = (dy + dy) - dx;

			for (i = 0; i < dx + 1; ++i) {
				//feed_memory(InitP[0] + i, window_height() - Iterate, 0x00ffff);
				bres_line(InitP[0] + i, Iterate, MidP[0], MidP[1], Shapes->Color);

				if (Dec >= 0) {
					Iterate += Sign;
					Dec -= (dx + dx);
					bres_line(InitP[0] + i, Iterate, MidP[0], MidP[1], Shapes->Color);
				}
				Dec += (dy + dy);
			}
		}
	}
	else {
		if (InitP[1] > FinP[1]) {
			Temp = InitP[0];
			InitP[0] = FinP[0]; FinP[0] = Temp;
			Temp = InitP[1];
			InitP[1] = FinP[1]; FinP[1] = Temp;
		}

		dx = (FinP[0] - InitP[0]);
		dy = (FinP[1] - InitP[1]);

		//Sign = (dx < 0) ? -1 : 1;
		//dx *= Sign;
		if (dx < 0) {
			dx = (~dx) + 1;
			Sign = -1;
		}

		if (dy != 0) {
			Iterate = InitP[0];
			Dec = (dx + dx) - dy;

			for (i = 0; i < dy + 1; ++i) {
				//feed_memory(Iterate, window_height() - InitP[1] - i, 0x00ffff);
				bres_line(Iterate, InitP[1] + i, MidP[0], MidP[1], Shapes->Color);

				if (Dec >= 0) {
					Iterate += Sign;
					Dec -= (dy + dy);
					bres_line(Iterate, InitP[1] + i, MidP[0], MidP[1], Shapes->Color);
				}
				Dec += (dx + dx);
			}
		}
	}
	
	return;
}

/*
void proj::first_tri_test() 
{
	bool Inside = false;

	uint64_t i = 0;
	uint64_t VertCount = 0;

        uint64_t V_i = 0;
        uint64_t V_m = 1;
        uint64_t V_f = 2;

	int64_t InitDx, InitDy;
	int64_t FinalDx, FinalDy;
	int64_t CrossDx, CrossDy;

	int64_t Clockwise = 0;

	uint64_t InitP[2] = { 0 };
	uint64_t MidP[2] = { 0 };
	uint64_t FinP[2] = { 0 };

	int64_t Dec = 0;
	int64_t Sign = 0;
	uint64_t Temp = 0;
	uint64_t Iterate = 0;

	if (Shapes->Vertices < 2) return;

	for (VertCount; VertCount < Shapes->Vertices; ++VertCount) {
		InitP[0] = (uint64_t) ( ((Shapes->Vert[V_i].Xpos - Xstart) * Xscale * Xsign) + StartWidth );
		InitP[1] = (uint64_t) ( window_height() - (((Shapes->Vert[V_i].Ypos - Ystart) * Yscale * Ysign) + StartHeight) );
		MidP[0] = (uint64_t) ( ((Shapes->Vert[V_m].Xpos - Xstart) * Xscale * Xsign) + StartWidth );
		MidP[1] = (uint64_t) ( window_height() - (((Shapes->Vert[V_m].Ypos - Ystart) * Yscale * Ysign) + StartHeight) );
		FinP[0] = (uint64_t) ( ((Shapes->Vert[V_f].Xpos - Xstart) * Xscale * Xsign) + StartWidth );
		FinP[1] = (uint64_t) ( window_height() - (((Shapes->Vert[V_f].Ypos - Ystart) * Yscale * Ysign) + StartHeight) );

		CrossDx = FinP[0] - InitP[0];
		CrossDy = FinP[1] - InitP[1];

		Clockwise = 0;
		Clockwise += 
			(Shapes->Vert[V_m].Xpos - Shapes->Vert[V_i].Xpos) * 
			(Shapes->Vert[V_m].Ypos + Shapes->Vert[V_i].Ypos);
		Clockwise += 
			(Shapes->Vert[V_f].Xpos - Shapes->Vert[V_m].Xpos) * 
			(Shapes->Vert[V_f].Ypos + Shapes->Vert[V_m].Ypos);
		Clockwise += 
			(Shapes->Vert[V_i].Xpos - Shapes->Vert[V_f].Xpos) * 
			(Shapes->Vert[V_i].Ypos + Shapes->Vert[V_f].Ypos);

		for (i = 0; i < Shapes->Vertices; ++i) {
			Inside = false;

			//fd

			//if ()
			
			if ( Shapes->Vert[i].Skip == true || i == V_i || i == V_m || i == V_f ) {
				Inside = false;
			}
		}

		if ( 
		(Clockwise > 0 && Shapes->Clockwise > 0) || 
		(Clockwise < 0 && Shapes->Clockwise < 0)
		) {
			if ( 
			((CrossDx > 0 && CrossDy > -CrossDx && CrossDy < CrossDx) || 
			 (CrossDx < 0 && CrossDy < -CrossDx && CrossDy > CrossDx)) ) {
				if (InitP[0] > FinP[0]) {
					Temp = InitP[0];
					InitP[0] = FinP[0]; FinP[0] = Temp;
					Temp = InitP[1];
					InitP[1] = FinP[1]; FinP[1] = Temp;
				}

				CrossDx = FinP[0] - InitP[0];
				CrossDy = FinP[1] - InitP[1];

				Sign = (CrossDy < 0) ? -1 : 1;
				CrossDy *= Sign;

				if (CrossDx != 0) {
					Iterate = InitP[1];
					Dec = (2 * CrossDy) - CrossDx;

					for (i = 0; i < CrossDx + 1; ++i) {
						feed_memory(InitP[0] + i, window_height() - Iterate, 0xff0000);

						if (Dec >= 0) {
							Iterate += Sign;
							Dec -= 2 * CrossDx;
						}
						Dec += 2 * CrossDy;
					}
				}
			}
			else {
				if (InitP[1] > FinP[1]) {
					Temp = InitP[0];
					InitP[0] = FinP[0]; FinP[0] = Temp;
					Temp = InitP[1];
					InitP[1] = FinP[1]; FinP[1] = Temp;
				}

				CrossDx = FinP[0] - InitP[0];
				CrossDy = FinP[1] - InitP[1];

				Sign = (CrossDx < 0) ? -1 : 1;
				CrossDx *= Sign;

				if (CrossDy != 0) {
					Iterate = InitP[0];
					Dec = (2 * CrossDx) - CrossDy;

					for (i = 0; i < CrossDy + 1; ++i) {
						feed_memory(Iterate, window_height() - InitP[1] - i, 0xff0000);

						if (Dec >= 0) {
							Iterate += Sign;
							Dec -= 2 * CrossDy;
						}
						Dec += 2 * CrossDx;
					}
				}
			}
		}

		(V_i == Shapes->Vertices - 1) ? V_i = 0 : ++V_i;
		(V_m == Shapes->Vertices - 1) ? V_m = 0 : ++V_m;
		(V_f == Shapes->Vertices - 1) ? V_f = 0 : ++V_f;
	}

	return;
}
*/

/*
//-------------------------------------------------	

	uint64_t Temp;
	uint64_t i, Iterate;
	uint64_t x_0, y_0, x_1, y_1;

        int64_t dx, dy;
	int64_t Dec, Sign;

	for (V_i = Vindex; V_i < Shapes->Vertices; ++V_i) {
		x_0 = (uint64_t) ( ((Shapes->Vert[V_i].Xpos - Xstart) * Xscale * Xsign) + StartWidth );
		y_0 = (uint64_t) ( window_height() - (((Shapes->Vert[V_i].Ypos - Ystart) * Yscale * Ysign) + StartHeight) );
		x_1 = (uint64_t) ( ((Shapes->Vert[V_f].Xpos - Xstart) * Xscale * Xsign) + StartWidth );
		y_1 = (uint64_t) ( window_height() - (((Shapes->Vert[V_f].Ypos - Ystart) * Yscale * Ysign) + StartHeight) );

		dx = (x_1 - x_0);
		dy = (y_1 - y_0);


		if ( ((dx > 0) && (dy > dx * -1) && (dy < dx)) || ((dx < 0) && (dy < dx * -1) && (dy > dx)) ) {
			if (x_0 > x_1) {
				Temp = x_0;
				x_0 = x_1; x_1 = Temp;
				Temp = y_0;
				y_0 = y_1; y_1 = Temp;
			}

			dx = (x_1 - x_0);
			dy = (y_1 - y_0);

			Sign = (dy < 0) ? -1 : 1;
			dy *= Sign;

			if (dx != 0) {
				Iterate = y_0;
				Dec = 2*dy - dx;

				for (i = 0; i < dx + 1; ++i) {
					feed_memory(x_0 + i, window_height() - Iterate, Shapes->Color);

					if (Dec >= 0) {
						Iterate += Sign;
						Dec -= 2*dx;
					}
					Dec += 2*dy;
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

			Sign = (dx < 0) ? -1 : 1;
			dx *= Sign;

			if (dy != 0) {
				Iterate = x_0;
				Dec = 2*dx - dy;

				for (i = 0; i < dy + 1; ++i) {
					feed_memory(Iterate, window_height() - y_0 - i, Shapes->Color);

					if (Dec >= 0) {
						Iterate += Sign;
						Dec -= 2*dy;
					}
					Dec += 2*dx;
				}
			}
		}

	}

	return;

//-------------------------------------------------	

	while (VertCount < Shapes->Vertices) {
		InitDx = ((Shapes->Vert[V_m].Xpos) - (Shapes->Vert[V_i].Xpos)) * Xscale;
		InitDy = ((Shapes->Vert[V_m].Ypos) - (Shapes->Vert[V_i].Ypos)) * Yscale;
		FinalDx = ((Shapes->Vert[V_f].Xpos) - (Shapes->Vert[V_m].Xpos)) * Xscale;
		FinalDy = ((Shapes->Vert[V_f].Ypos) - (Shapes->Vert[V_m].Ypos)) * Yscale;
		CrossDx = ((Shapes->Vert[V_f].Xpos) - (Shapes->Vert[V_i].Xpos)) * Xscale;
		CrossDy = ((Shapes->Vert[V_f].Ypos) - (Shapes->Vert[V_i].Ypos)) * Yscale;

		InitP[0] = ((Shapes->Vert[V_i].Xpos - Xstart) * Xscale * Xsign) + StartWidth;
		InitP[1] = ((Shapes->Vert[V_i].Ypos - Ystart) * Yscale * Ysign) + StartHeight;
		MidP[0] = ((Shapes->Vert[V_m].Xpos - Xstart) * Xscale * Xsign) + StartWidth;
		MidP[1] = ((Shapes->Vert[V_m].Ypos - Ystart) * Yscale * Ysign) + StartHeight;
		FinP[0] = ((Shapes->Vert[V_f].Xpos - Xstart) * Xscale * Xsign) + StartWidth;
		FinP[1] = ((Shapes->Vert[V_f].Ypos - Ystart) * Yscale * Ysign) + StartHeight;


		


		++VertCount;
	}
*/
