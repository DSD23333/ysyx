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

#include "utils.h"
#include <monitor/sdb/expr.h>
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>
#include <time.h>

#define NR_WP 32
#define EXPR_LEN 32

typedef struct watchpoint {
  int idx; // this is the original identity in pool (a arry);
  struct watchpoint *next;

  bool used;
  bool enable;
  int hit_count;
  char expr[EXPR_LEN];
  uint32_t old_value;
  uint32_t last_value;

} WP;

bool init_flag;
static WP wp_pool[NR_WP] = {};
static WP *head = NULL, *free_ = NULL; // head for used, free_ for unused

static void clean_wp(WP *wp_del){
    wp_del->used = 0;
    wp_del->hit_count = 0;
    for(int i=0;i<EXPR_LEN;i++){wp_del->expr[i]=0;}
    wp_del->old_value = 0;
    wp_del->last_value = 0;
}
void print_wp(){
  if(head == NULL){
    printf("no watchpoint was set\n");
  }
  else {
      WP *print_ptr = head;    
      while (print_ptr) {
        printf(ANSI_FG_RED"id"ANSI_NONE" \t\t= %d\n",print_ptr->idx);
        printf("enable \t\t= %d\n",print_ptr->enable);
        printf("hit_count \t= %d\n",print_ptr->hit_count);
        printf("expr \t\t= "ANSI_FG_RED"%s"ANSI_NONE"\n",print_ptr->expr);
        printf("old_value  \t= %u\n \t\t%08x\n",print_ptr->old_value, print_ptr->old_value);
        printf("last_value \t= %u\n \t\t%08x\n",print_ptr->last_value, print_ptr->last_value);
        printf("===================================\n");

        print_ptr = print_ptr->next;
      }
  }
}

int update_wp(){
    int flag = 0;
    if(head != NULL){
        WP *update_ptr = head;
        bool success = 0;
        while (update_ptr) {
            if(update_ptr->enable){
                uint32_t last_value = expr(update_ptr->expr, &success);
                if(!success){assert(0);}
                if(last_value != update_ptr->last_value){flag = 1;}
                update_ptr->old_value = update_ptr->last_value;
                update_ptr->last_value = last_value;
            }
            update_ptr = update_ptr->next;
        }
    }
  return flag;
}

void init_wp_pool() {
  init_flag = true;
  int i;
  for (i = 0; i < NR_WP; i ++) {
    wp_pool[i].idx = i;
    wp_pool[i].next = (i == NR_WP - 1 ? NULL : &wp_pool[i + 1]); // linear linked list

    wp_pool[i].used = 0;
    wp_pool[i].enable = 0;
    wp_pool[i].hit_count = 0;
    for(int j=0; j<EXPR_LEN;j++){wp_pool[i].expr[j] = 0;}
    wp_pool[i].old_value = 0;
    wp_pool[i].last_value= 0;
  }

  head = NULL;
  free_ = wp_pool; // when init the whole linked list is unused
}

WP* new_wp(char *expr_form_arg){
  if(!init_flag){init_wp_pool();}

  WP* new_wp = NULL;
  if(free_ == NULL){
    printf("there is no watchpoint available or the pool is uninit\n");
    return NULL;
  }
  else {

    bool success = 0;
    uint32_t init_value = expr(expr_form_arg, &success);
    if(!success){return NULL;}

    new_wp = free_;
    free_ = free_->next;

    new_wp->next = head;
    head = new_wp;

    for(int i=0; (i<EXPR_LEN && expr_form_arg[i]!='\0'); i++){
      new_wp->expr[i] = expr_form_arg[i];
    }

    new_wp->used = 1;
    new_wp->enable = 1;

    new_wp->last_value = init_value;
  }
  return new_wp;
}

void free_wp(int idx){
  if(init_flag == 0){
    printf("wp pool not init at all\n");
    return;
  }

  WP *wp_del = wp_pool + idx;
  WP *wp_del_pre = head;
  if(wp_del->used == 1){
    if(wp_del == head){
        clean_wp(wp_del);
        head = wp_del->next;
    }
    else {
      while (wp_del_pre->next != wp_del) {
        wp_del_pre = wp_del_pre->next;
      }
        clean_wp(wp_del);
      wp_del_pre->next = wp_del->next;
    }

    wp_del->next = free_;
    free_ = wp_del;
  }
  else {
    printf("this watchpoint is unused\n");
  }
}
