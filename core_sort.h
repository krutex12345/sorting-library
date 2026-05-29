#ifndef CORE_SORT_H
#define CORE_SORT_H

typedef enum {
    ENGINE_ALG_BUBBLE = 10,
    ENGINE_ALG_INSERTION,
    ENGINE_ALG_SELECTION,
    ENGINE_ALG_COMB,
    ENGINE_ALG_SHELL,
    ENGINE_ALG_QUICK,
    ENGINE_ALG_MERGE,
    ENGINE_ALG_HEAP
} SORT_ALGORITHM;

typedef enum {
    ORDER_DIRECT = 1,
    ORDER_REVERSE = -1
} SORT_ORDER;

typedef enum {
    STATUS_SUCCESS = 0,
    STATUS_ERR_EMPTY_PTR = -11,
    STATUS_ERR_INVALID_SIZE = -12,
    STATUS_ERR_ELEM_WIDTH = -13,
    STATUS_ERR_CALLBACK_NULL = -14,
    STATUS_ERR_UNKNOWN_METHOD = -15
} ENGINE_STATUS;

int execute_array_sort(void *t_arr, 
                       int cnt, 
                       int sz, 
                       int (*cmp)(void *, void *), 
                       SORT_ALGORITHM al, 
                       SORT_ORDER od);

#endif