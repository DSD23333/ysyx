#include <sys/time.h>
#include <stdint.h>
#include <stdio.h>

#include <NDL.h>

int main(){
	printf("hi this is timer test\n");
	NDL_Init(0);

	uint32_t program_ms = NDL_GetTicks();
	printf("the program is run for %u ms\n", program_ms);
	int i = 1;
	while (1) {
		uint32_t program_ms = NDL_GetTicks();
		if(program_ms / 1000 > i){
			printf("the program is run for %u ms\n", program_ms);
			i ++;
		}
	}


	return 0;
}
