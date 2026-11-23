#ifndef __CPU_IFETCH_H__

#include <memory/vaddr.h>

// better code: I change the *pc -> *snpc
// in parent level code it pass snpc in here, and before eval, snpc = pc.
static inline uint32_t inst_fetch(vaddr_t *snpc, int len) {
    uint32_t inst = vaddr_ifetch(*snpc, len);
    (*snpc) += len;
    return inst;
}

#endif
