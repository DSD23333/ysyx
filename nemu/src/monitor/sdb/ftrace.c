#include <common.h>

//NOTE: extern var type def
struct func_symbol {
    char *name;
    uint32_t addr;
    uint32_t size;
    struct func_symbol *next;
};
typedef  struct func_symbol func_symbol;

struct func_symbol_tab{
    int count;
    func_symbol *st;
    func_symbol *ed;
};
typedef struct func_symbol_tab func_symbol_tab;
void elf_parse(char *filename);
extern func_symbol_tab func_tab;
//NOTE: extern var type def end



struct addr_pair {
    uint32_t st;
    uint32_t ed;
};
typedef struct addr_pair addr_pair;

static addr_pair *addr_pair_tab;
static char      **name_tab;

static int count = 0;
static void init_func_data(){
    count = func_tab.count;
    name_tab = calloc(count, sizeof(char *));
    addr_pair_tab = calloc(count, sizeof(addr_pair*));

    func_symbol *now = func_tab.st;
    for(int i = 0; i < count; i++){
        addr_pair_tab[i].st = now->addr;
        addr_pair_tab[i].ed = now->addr + (now->size - 4);
        name_tab[i] = calloc(1, sizeof(char) * strlen(now->name) + 1);
        strcpy(name_tab[i], now->name);
    
        now = now->next;
    }
}

static void check_parse_res(){
    for(int i = 0; i < count; i++){
        printf("low: 0x%08x hi: 0x%08x\t",addr_pair_tab[i].st, addr_pair_tab[i].ed);
        printf("%s\n", name_tab[i]);
    }
}

void init_ftrace(char *filename){
    elf_parse(filename);
    init_func_data();
    check_parse_res();
}


void ftrace(paddr_t addr){


}
