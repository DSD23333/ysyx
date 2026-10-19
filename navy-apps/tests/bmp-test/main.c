#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <NDL.h>
#include <BMP.h>

int main() {
	NDL_Init(0);
	// w and h will init as the size of bmp img
	int w, h;
	void *bmp = BMP_Load("/share/pictures/projectn.bmp", &w, &h);
	assert(bmp);

	// we  just want to creat a canvas whose size is bmp size
	// maybe we dont want to use the whole screen
	NDL_OpenCanvas(&w, &h);
	NDL_DrawRect(bmp, 0, 0, w, h);

	free(bmp);
	NDL_Quit();
	printf("Test ends! Spinning...\n");

	while (1);
	return 0;
}
