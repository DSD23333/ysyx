/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include "sdb.h"
#include <assert.h>
#include <stdio.h>

#define NR_WP 32
#define VAR_NAME_LEN 32

typedef struct watchpoint {
  int idx; // this is the original identity in pool (a arry);
  struct watchpoint *next;

  /* TODO: Add more members if necessary */
  bool enable;
  int hit_count;
  char var_name[VAR_NAME_LEN];

} WP;

static WP wp_pool[NR_WP] = {};
static WP *head = NULL, *free_ = NULL; // head for used, free_ for unused

void init_wp_pool() {
  int i;
  for (i = 0; i < NR_WP; i ++) {
    wp_pool[i].idx = i;
    wp_pool[i].next = (i == NR_WP - 1 ? NULL : &wp_pool[i + 1]); // linear linked list

    wp_pool[i].enable = 0;
    wp_pool[i].hit_count = 0;
    for(int j=0; j<VAR_NAME_LEN;j++){wp_pool[i].var_name[j] = 0;}
  }

  head = NULL;
  free_ = wp_pool; // when init the whole linked list is unused
}

/* TODO: Implement the functionality of watchpoint */
WP* new_wp(){
  WP* unused_wp = NULL;
  if(free_ == NULL){
    printf("there is no watchpoint available or the pool is uninit\n"); assert(0);
  }
  else {
    unused_wp = free_;
    free_ = free_->next;

    unused_wp->next = head;
    head = unused_wp;
  }
  return unused_wp;
}
void free_wp(WP *wp){
  
    wp->next = free_;
    free_ = wp;
}
