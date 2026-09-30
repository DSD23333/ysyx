#include <stdlib.h>
#include <cpu/decode.h>

struct state_node {
    
}
void init_dead_loop();

static void check_or_add(Decode *s){



}

void dead_loop_check(Decode *s){
    if(s->dnpc != s->pc + 4){
        check_or_add(s);
    }
}
