#ifndef __LOADER_H__
#define __LOADER_H__

#include <proc.h>
uintptr_t loader(PCB *pcb, const char *filename);
void naive_uload(PCB *pcb, const char *filename);



#endif
