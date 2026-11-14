#include <unistd.h>
#include <stdio.h>

int main() {
	write (1, "hi ysyx, i'm dsd, nice to meet you!\n", 36);
	write (1, "Hello BUG!\n", 11);
  
	while (1) {
	
	}

  // int i = 2;
  // volatile int j = 0;
  // while (1) {
  //   j ++;
  //   if (j == 10000) {
  //     printf("Hello World from Navy-apps for the %dth time!\n", i ++);
  //     j = 0;
  //   }
  // }
  return 0;
}
