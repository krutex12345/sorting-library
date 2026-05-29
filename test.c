#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "core_sort.h"

#define SIZE_INT_ARR 12
#define SIZE_DBL_ARR 6
#define SIZE_STR_ARR 5

int match_integers(void *p1, void *p2) {
    int v1 = *(int *)p1;
    int v2 = *(int *)p2;
    return (v1 > v2) - (v1 < v2);
}

int match_doubles(void *p1, void *p2) {
    double v1 = *(double *)p1;
    double v2 = *(double *)p2;
    return (v1 > v2) - (v1 < v2);
}

int match_strings(void *p1, void *p2) {
    char *s1 = *(char **)p1;
    char *s2 = *(char **)p2;
    return strcmp(s1, s2);
}

static const char *fetch_method_title(SORT_ALGORITHM al) {
    switch(al) {
        case ENGINE_ALG_BUBBLE:    return "Bubble";
        case ENGINE_ALG_INSERTION: return "Insertion";
        case ENGINE_ALG_SELECTION: return "Selection";
        case ENGINE_ALG_COMB:      return "Comb";
        case ENGINE_ALG_SHELL:     return "Shell";
        case ENGINE_ALG_QUICK:     return "Quick";
        case ENGINE_ALG_MERGE:     return "Merge";
        case ENGINE_ALG_HEAP:      return "Heap";
        default:                   return "Unknown";
    }
}

int main(void) {
    srand((unsigned int)time(NULL));

    printf("--- RUNTIME TESTING ENGINE ---\n\n");

    int source_ints[SIZE_INT_ARR] = {45, -12, 89, 0, 7, -3, 104, 23, 15, 8, -90, 4};
    int working_ints[SIZE_INT_ARR];
    
    printf("[ST_1] ALG: %s (DIR_UP)\n", fetch_method_title(ENGINE_ALG_SHELL));
    printf(" ORIG: ");
    for(int i = 0; i < SIZE_INT_ARR; i++) {
        working_ints[i] = source_ints[i];
        printf("%d ", source_ints[i]);
    }
    printf("\n");

    int r1 = execute_array_sort(working_ints, SIZE_INT_ARR, sizeof(int), match_integers, ENGINE_ALG_SHELL, ORDER_DIRECT);
    printf(" RES (%d): ", r1);
    for(int i = 0; i < SIZE_INT_ARR; i++) printf("%d ", working_ints[i]);
    printf("\n\n");


    double source_dbls[SIZE_DBL_ARR];
    double working_dbls[SIZE_DBL_ARR];

    printf("[ST_2] ALG: %s (DIR_DOWN)\n", fetch_method_title(ENGINE_ALG_QUICK));
    printf(" GEN: ");
    for(int i = 0; i < SIZE_DBL_ARR; i++) {
        source_dbls[i] = (double)(rand() % 200 - 100) / 4.5;
        working_dbls[i] = source_dbls[i];
        printf("%.3f ", source_dbls[i]);
    }
    printf("\n");

    int r2 = execute_array_sort(working_dbls, SIZE_DBL_ARR, sizeof(double), match_doubles, ENGINE_ALG_QUICK, ORDER_REVERSE);
    printf(" RES (%d): ", r2);
    for(int i = 0; i < SIZE_DBL_ARR; i++) printf("%.3f ", working_dbls[i]);
    printf("\n\n");


    char *source_strs[SIZE_STR_ARR] = {"Tesla", "Audi", "BMW", "Porsche", "Mercedes"};
    char *working_strs[SIZE_STR_ARR];

    printf("[ST_3] ALG: %s (ALPHABET)\n", fetch_method_title(ENGINE_ALG_MERGE));
    printf(" ORIG: ");
    for(int i = 0; i < SIZE_STR_ARR; i++) {
        working_strs[i] = source_strs[i];
        printf("\"%s\" ", source_strs[i]);
    }
    printf("\n");

    int r3 = execute_array_sort(working_strs, SIZE_STR_ARR, sizeof(char *), match_strings, ENGINE_ALG_MERGE, ORDER_DIRECT);
    printf(" RES (%d): ", r3);
    for(int i = 0; i < SIZE_STR_ARR; i++) printf("%s ", working_strs[i]);
    printf("\n\n-------------------------------------\n");

    return 0;
}