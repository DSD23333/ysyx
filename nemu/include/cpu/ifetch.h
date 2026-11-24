#ifndef __CPU_IFETCH_H__

#include <memory/vaddr.h>

static inline uint32_t inst_fetch(vaddr_t *snpc, int len) {
    uint32_t inst = vaddr_ifetch(*snpc, len);
    (*snpc) += len;
    return inst;
}

#endif
