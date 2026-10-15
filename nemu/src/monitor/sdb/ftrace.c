#include <common.h>
#include <utils.h>
#include <generated/autoconf.h>

#include <cpu/decode.h>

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
extern func_symbol_tab func_tab;
//NOTE: extern var type def end


// FIXME: add free func when nemu exit
// FIXME: add free func when nemu exit
// FIXME: add free func when nemu exit

struct addr_pair {
    uint32_t low;
    uint32_t hi;
};
typedef struct addr_pair addr_pair;

static addr_pair *addr_pair_tab;
static char      **name_tab;

static int func_count = 0;
static void init_func_data()__attribute_used__;
static void init_func_data(){
    func_count = func_tab.count;
    name_tab = calloc(func_count, sizeof(char *));
    addr_pair_tab = calloc(func_count, sizeof(addr_pair*));

    func_symbol *now = func_tab.st;
    for(int i = 0; i < func_count; i++){
        addr_pair_tab[i].low = now->addr;
        addr_pair_tab[i].hi = now->addr + (now->size - 4);
        name_tab[i] = calloc(1, sizeof(char) * strlen(now->name) + 1);
        strcpy(name_tab[i], now->name);
    
        now = now->next;
    }
}


static void check_parse_res()__attribute_used__;
static void check_parse_res(){
    for(int i = 0; i < func_count; i++){
        printf("low: 0x%08x hi: 0x%08x\t",addr_pair_tab[i].low, addr_pair_tab[i].hi);
        printf("%s\n", name_tab[i]);
    }
}

void init_ftrace(){
    init_func_data();
}


struct trace_node {
    uint32_t     func_addr;
    int          name_idx;

    uint32_t     inst_addr;
    int          is_ret;
    struct trace_node *next;
};
typedef struct trace_node trace_node;

trace_node *node_st = NULL;
trace_node *node_ed = NULL;

int ftrace_count = 0;

void print_ftrace(){
#ifndef CONFIG_FTRACE
    printf("ftrace is close in menuconfig\n");
    return;
#endif
    trace_node *print_st = node_st;
    printf("ftrace count: %d\n", ftrace_count);
    int call = 0;

    while (print_st != NULL) {
        print_st->is_ret == 1 ? call-- : call++;
        if(call < 0) call = 0;

        printf("0x%08x ",           print_st->inst_addr);

        for(int i = 0; i < call; i++) printf("  ");
        print_st->is_ret == 1 ? printf(ANSI_FG_RED"ret"ANSI_NONE) : printf(ANSI_FG_GREEN"call"ANSI_NONE);

        printf("  [%s@0x%08x]\n",name_tab[print_st->name_idx], print_st->func_addr);

        print_st = print_st->next;
    }
}

void ftrace(Decode *s){
#if defined CONFIG_FTRACE
    if(BITS(s->isa.inst, 6, 0) == 0b1101111 || BITS(s->isa.inst, 6, 0) == 0b1100111){
        ftrace_count ++;
        trace_node *new = calloc(1, sizeof(trace_node));
            new->is_ret = 0;
            new->next   = NULL;
        new->inst_addr  = s->pc;
        new->func_addr  = s->dnpc;
        if(BITS(s->isa.inst, 11, 7) == 0) new->is_ret = 1;
        for(int i = 0; i < func_count; i++){
            if(new->func_addr >= addr_pair_tab[i].low && new->func_addr <= addr_pair_tab[i].hi){
                new->name_idx = i;
            }
        }

        if(node_st ==  NULL){
            node_st = new;
            node_ed = new;
        }else {
            node_ed->next = new;
            node_ed = new;
        }
    }
#endif
}












