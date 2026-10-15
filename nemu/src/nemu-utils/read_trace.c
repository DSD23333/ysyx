#include <common.h>
#include <stdio.h>

static FILE *f = NULL;
static int line_len = 0;
static char *line_space = NULL;

void init_extern_disasm(char *filename){
	f = fopen(filename, "r");
	if(f == NULL) {Assert(0, "extern disasm open file");};

    int ch;
    while ((ch = fgetc(f)) != EOF && ch != '\n') {
        line_len++;
    }
    if (ch == '\n') {
        line_len++;
    }
    rewind(f);

    line_space = (char *)malloc(line_len + 1);
    assert(line_space != NULL);

    Log("extern disasm read done");
}

void print_extern_disasm_line(paddr_t addr){
	if(addr < CONFIG_MBASE || addr >= CONFIG_MBASE + CONFIG_MSIZE){
		printf("error addr[0x%08x] to read\n", addr);
		return;
	};
	int line = (addr - CONFIG_MBASE) / 4;


    if (fseek(f, line * line_len, SEEK_SET) != 0) {
        line_space[0] = '\0';
        return;
    }
    
    if (fgets(line_space, line_len + 1, f) == NULL) {
		printf("addr[0x%08x]may in app not in host program(OS or baremetal program)\n", addr);
        line_space[0] = '\0';
    }

    printf("%s",line_space);
};



