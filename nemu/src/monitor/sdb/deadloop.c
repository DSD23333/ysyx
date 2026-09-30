#include <stdlib.h>
#include <cpu/decode.h>
#include <cpu/cpu.h>

//NOTE: these code is RISCV ISA depend maybe we need to fix this
//NOTE: these code is RISCV ISA depend maybe we need to fix this
//NOTE: these code is RISCV ISA depend maybe we need to fix this

#define gpr_cpunt MUXDEF(CONFIG_RVE, 16, 32)

struct state_node {
    vaddr_t jb_addr;
    word_t gpr[gpr_cpunt];
    struct state_node *next;
};
typedef struct state_node state_node;

static state_node *head_node = NULL;
static state_node *end_node = NULL;
static state_node *end_sentinel = NULL; //TODO: we need to set end_sentinel->next = NULL

void init_dead_loop(){
}

extern CPU_state cpu;
static void check_or_add(Decode *s){
    if(head_node == NULL){
        state_node *new = calloc(1, sizeof(state_node));
        new->jb_addr = s -> pc;
        for(int i = 0; i < gpr_cpunt; i++){
            new->gpr[i] = cpu.gpr[i];
        }

        head_node = new;
        end_node  = new;
        new -> next = end_sentinel;
        return;
    }

    state_node *check_head = head_node;
    while (check_head -> next != NULL){
        if(s->pc == check_head->jb_addr){
            bool diff = 0;
            for(int i = 0; i < gpr_cpunt; i++){
                if(cpu.gpr[i] != check_head->gpr[i]){
                    diff = 1;
                }
            }
            if(diff == 1){
                check_head = check_head ->next;
                continue;
            }else{
                set_nemu_state(NEMU_STOP, s->pc, 1);
                return;
            }
        }else {
            check_head = check_head ->next;
            continue;
        }
    }

    state_node *new = calloc(1, sizeof(state_node));
    new->jb_addr = s -> pc;
    for(int i = 0; i < gpr_cpunt; i++){
        new->gpr[i] = cpu.gpr[i];
    }
    end_node -> next = new;
    end_node = new;
    new->next = end_sentinel;
}

//NOTE: when we run this func in parent level code, we have already execu the jump or branch inst
void dead_loop_check(Decode *s){
    if(s->dnpc != s->snpc){
        check_or_add(s);
    }
}
