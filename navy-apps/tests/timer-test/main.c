#include <sys/time.h>
#include <stdint.h>
#include <stdio.h>

int main(){
	printf("hi this is timer test\n");

	struct timeval now = {};
	gettimeofday(&now, NULL);
	
	int i = 1;
	while (1) {
		if(now.tv_sec < i) {
			gettimeofday(&now, NULL);
		}
		else {
			printf("hi\n");
			i++;
		}
	}

	return 0;
}
