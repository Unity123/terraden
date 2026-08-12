#include "video.h"
#include "mouse.h"
#include <conio.h>

int main(int argc, char* argv[]) {
	if (mouseinit()) {
		return 1;
	};
	vidinit();
	
	while (1) {
		pollmouse();
		cls();
		plot(mousex(), mousey(), 15);
		plot(mousex() - 1, mousey(), 15);
		plot(mousex() + 1, mousey(), 15);
		plot(mousex(), mousey() + 1, 15);
		plot(mousex(), mousey() - 1, 15);
		flip();
	};

	vidend();
	mouseend();

	return 0;
};
