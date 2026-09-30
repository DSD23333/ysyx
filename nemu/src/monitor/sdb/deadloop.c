#include <stdlib.h>
#include <cpu/decode.h>
#include <cpu/cpu.h>

//NOTE: these code is RISCV ISA depend maybe we need to fix this
//NOTE: these code is RISCV ISA depend maybe we need to fix this
//NOTE: these code is RISCV ISA depend maybe we need to fix this

#define gpr_count MUXDEF(CONFIG_RVE, 16, 32)

struct state_node {
    vaddr_t jb_addr;
    word_t gpr[gpr_count];
    struct state_node *next;
};
typedef struct state_node state_node;

static state_node *head_node = NULL;

void init_dead_loop(){
}

extern CPU_state cpu;
//NOTE: this is not my first verison, but i want to make my linked list better
// and AI said we can just insert the new node to head since we just need a pool and we dont care the inner order
// so we only need to maintain the *head_node
static void check_or_add(Decode *s){
state_node *curr = head_node;
    while (curr != NULL) {
        if (curr->jb_addr == s->pc) {
            bool diff = false;
            for (int i = 0; i < gpr_count; i++) {
                if (cpu.gpr[i] != curr->gpr[i]) {
                    diff = true;
                    break;
                }
            }

            if (!diff) {
                set_nemu_state(NEMU_STOP, s->pc, 1);
                return;
            }
        }
        curr = curr->next;
    }

    state_node *new = calloc(1, sizeof(state_node));
    new->jb_addr = s -> pc;
    for(int i = 0; i < gpr_count; i++){
        new->gpr[i] = cpu.gpr[i];
    }

    new->next = head_node;
    head_node = new;
}

//NOTE: when we run this func in parent level code, we have already execu the jump or branch inst
void dead_loop_check(Decode *s){
    if(s->dnpc != s->snpc){
        check_or_add(s);
    }
}
