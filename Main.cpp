#include "GameTime.h"

double Xtran = 0.0;
double Ytran = 0.0; 

void make_star(proj & Proj);
void make_complex(proj & Proj);
void make_shine(proj & Proj);
void fucked_up_square(proj & Proj);

void view_scale(proj & Proj)
{
	long StartX;
	long StartY;
	uint32_t Stretch;

	StartX = ( Proj.window_width() - (Stretch = Proj.window_height()) );
	StartY = 0;
	if (StartX < 0) {
		StartX = 0;
		StartY = (Proj.window_height() - (Stretch = Proj.window_width()) );
	}
	
	Proj.Viewport(StartX / 2, StartY / 2, Stretch, Stretch);
	Proj.scale_2D(-10, 10, 10, -10); // Left Right Up Down
	//Proj.scale_2D(10, -10, 10, -10); // Reversed X
	//Proj.scale_2D(-10, 10, -10, 10); // Reversed Y
	//Proj.scale_2D(10, -10, -10, 10); // Reversed

	return;
}
int APIENTRY WinMain(HINSTANCE Instance, HINSTANCE prevInstance, LPSTR cmdLine, int cmdShow) {
	MSG message;
	const char WINDOW_HEADER[] = "Ga(y)me";

	proj Proj(30, Instance, WINDOW_HEADER);

	/* Build Functions Here */ {
		//make_shine(Proj);
		//make_star(Proj);
		make_complex(Proj);
		//fucked_up_square(Proj);
	}

	while (Proj.check_running()) {
		view_scale(Proj);

		/* Drawing Functions Here */ {
			//Proj.outline_test(0);
			Proj.bres_test(0);
			//for (int i = 0; i < 9; ++i) Proj.first_tri_test(i * 2 + 1);
			Proj.first_tri_test(0);

			Proj.boarder_test();
			Proj.scale_test();
		}

		Proj.stretch_refresh(&message);
	}

	return 0;
}



void fucked_up_square(proj & Proj)
{
        Proj.build_prism(14, false, 0xa000a0);

        Proj.vertex_coord(0 + Xtran, 0 + Ytran, 0);
        Proj.vertex_coord(2 + Xtran, 0 + Ytran, 0);
        Proj.vertex_coord(0 + Xtran, 2 + Ytran, 0);
        Proj.vertex_coord(2 + Xtran, 2 + Ytran, 0);

        Proj.end_prism();
}
void make_star(proj & Proj)
{
        Proj.build_prism(14, false, 0xa000a0);

        Proj.vertex_coord(0 + Xtran, 4 + Ytran, 0);
        Proj.vertex_coord(2 + Xtran, 2 + Ytran, 0);
        Proj.vertex_coord(4 + Xtran, 2 + Ytran, 0);
        Proj.vertex_coord(2 + Xtran, 0 + Ytran, 0);
        Proj.vertex_coord(2 + Xtran, -2 + Ytran, 0);

        Proj.vertex_coord(0.5 + Xtran, 0 + Ytran, 0);
        Proj.vertex_coord(1 + Xtran, 0.5 + Ytran, 0);
        Proj.vertex_coord(0 + Xtran, 2 + Ytran, 0);
        Proj.vertex_coord(-1 + Xtran, 0.5 + Ytran, 0);
        Proj.vertex_coord(-0.5 + Xtran, 0 + Ytran, 0);

        Proj.vertex_coord(-2 + Xtran, -2 + Ytran, 0);
        Proj.vertex_coord(-2 + Xtran, 0 + Ytran, 0);
        Proj.vertex_coord(-4 + Xtran, 2 + Ytran, 0);
        Proj.vertex_coord(-2 + Xtran, 2 + Ytran, 0);

        Proj.end_prism();
}
void make_complex(proj & Proj) 
{
        Proj.build_prism(18, false, 0xa000a0);
	
        Proj.vertex_coord(1 + Xtran, 0 + Ytran, 0);
        Proj.vertex_coord(2 + Xtran, 0 + Ytran, 0);
        Proj.vertex_coord(3 + Xtran, 1 + Ytran, 0);
        Proj.vertex_coord(3 + Xtran, 2 + Ytran, 0);
        Proj.vertex_coord(2 + Xtran, 3 + Ytran, 0);
	
        Proj.vertex_coord(2.5 + Xtran, 3.75 + Ytran, 0);
        Proj.vertex_coord(5 + Xtran, 4 + Ytran, 0);
	
        Proj.vertex_coord(2 + Xtran, -3 + Ytran, 0); // -2
        Proj.vertex_coord(6 + Xtran, -6.5 + Ytran, 0);
        Proj.vertex_coord(3 + Xtran, -6 + Ytran, 0);
        Proj.vertex_coord(1.5 + Xtran, -8 + Ytran, 0);
        Proj.vertex_coord(0 + Xtran, -6 + Ytran, 0);
        Proj.vertex_coord(-3 + Xtran, -6.5 + Ytran, 0);
        Proj.vertex_coord(1 + Xtran, -3 + Ytran, 0); // 5
        Proj.vertex_coord(-2 + Xtran, 4 + Ytran, 0);

        Proj.vertex_coord(1 + Xtran, 3 + Ytran, 0);
        Proj.vertex_coord(0 + Xtran, 2 + Ytran, 0);
        Proj.vertex_coord(0 + Xtran, 1 + Ytran, 0);
	
        Proj.end_prism();

        return;
}
void make_shine(proj & Proj)
{
        Proj.build_prism(8, false, 0xa000a0);
	
        Proj.vertex_coord(-1 + Xtran, 1 + Ytran, 0);
        Proj.vertex_coord(0 + Xtran, 5 + Ytran, 0);
        Proj.vertex_coord(1 + Xtran, 1 + Ytran, 0);
	
        Proj.vertex_coord(5 + Xtran, 0 + Ytran, 0);
	
        Proj.vertex_coord(1 + Xtran, -1 + Ytran, 0);
        Proj.vertex_coord(0 + Xtran, -5 + Ytran, 0);
        Proj.vertex_coord(-1 + Xtran, -1 + Ytran, 0);

        Proj.vertex_coord(-5 + Xtran, 0 + Ytran, 0);
	
        Proj.end_prism();
}
