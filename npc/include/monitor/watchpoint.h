#ifndef __WATCHPOINT_H__
#define __WATCHPOINT_H__

typedef struct watchpoint {} WP;

void init_wp_pool();
WP*  new_wp(char *expr);
void free_wp(int idx);

void print_wp();
int  update_wp();

#endif

