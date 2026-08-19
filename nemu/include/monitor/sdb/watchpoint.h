#ifndef __WATCHPOINT_H__
#define __WATCHPOINT_H__

typedef struct watchpoint {} WP;

void init_wp_pool();
WP* new_wp();
void free_wp(int idx);

#endif
