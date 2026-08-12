#include "video.h"
#include <conio.h>

int main(int argc, char* argv[]) {
	vidinit();
	
	plot(100, 100, 1);
	plot(150, 100, 2);
	plot(100, 150, 3);

	getch();

	vidend();

	return 0;
};