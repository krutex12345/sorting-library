#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "core_sort.h"

static void invert_mem_blocks(void *b1, void *b2, int sz) {
    unsigned char *p1 = (unsigned char *)b1;
    unsigned char *p2 = (unsigned char *)b2;
    int idx = 0;
    while (idx < sz) {
        unsigned char tmp = p1[idx];
        p1[idx] = p2[idx];
        p2[idx] = tmp;
        idx++;
    }
}

static void process_bubble(char *base, int cnt, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    int i = 0;
    while (i < cnt - 1) {
        int j = 0;
        while (j < cnt - i - 1) {
            char *m1 = base + j * sz;
            char *m2 = base + (j + 1) * sz;
            if ((od == ORDER_DIRECT && cmp(m1, m2) > 0) ||
                (od == ORDER_REVERSE && cmp(m1, m2) < 0)) {
                invert_mem_blocks(m1, m2, sz);
            }
            j++;
        }
        i++;
    }
}

static void process_insertion(char *base, int cnt, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    int i = 1;
    while (i < cnt) {
        int j = i;
        while (j > 0) {
            char *curr = base + j * sz;
            char *prev = base + (j - 1) * sz;
            if ((od == ORDER_DIRECT && cmp(prev, curr) > 0) ||
                (od == ORDER_REVERSE && cmp(prev, curr) < 0)) {
                invert_mem_blocks(prev, curr, sz);
                j--;
            } else {
                break;
            }
        }
        i++;
    }
}

static void process_selection(char *base, int cnt, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    int i = 0;
    while (i < cnt - 1) {
        int tgt = i;
        int j = i + 1;
        while (j < cnt) {
            char *best = base + tgt * sz;
            char *curr = base + j * sz;
            if ((od == ORDER_DIRECT && cmp(best, curr) > 0) ||
                (od == ORDER_REVERSE && cmp(best, curr) < 0)) {
                tgt = j;
            }
            j++;
        }
        if (tgt != i) {
            invert_mem_blocks(base + i * sz, base + tgt * sz, sz);
        }
        i++;
    }
}

static void process_comb(char *base, int cnt, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    int stp = cnt;
    int act = 1;
    while (stp > 1 || act) {
        stp = (stp * 10) / 13;
        if (stp < 1) stp = 1;
        act = 0;
        int i = 0;
        while (i < cnt - stp) {
            char *m1 = base + i * sz;
            char *m2 = base + (i + stp) * sz;
            if ((od == ORDER_DIRECT && cmp(m1, m2) > 0) ||
                (od == ORDER_REVERSE && cmp(m1, m2) < 0)) {
                invert_mem_blocks(m1, m2, sz);
                act = 1;
            }
            i++;
        }
    }
}

static void process_shell(char *base, int cnt, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    int gp = cnt / 2;
    while (gp > 0) {
        int i = gp;
        while (i < cnt) {
            int j = i;
            while (j >= gp) {
                char *curr = base + j * sz;
                char *chk = base + (j - gp) * sz;
                if ((od == ORDER_DIRECT && cmp(chk, curr) > 0) ||
                    (od == ORDER_REVERSE && cmp(chk, curr) < 0)) {
                    invert_mem_blocks(chk, curr, sz);
                    j -= gp;
                } else {
                    break;
                }
            }
            i++;
        }
        gp /= 2;
    }
}

static void quick_split(char *base, int fst, int lst, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    if (fst >= lst) return;
    char *pvt = base + ((fst + lst) / 2) * sz;
    char *pvt_cp = malloc(sz);
    if (!pvt_cp) return;
    memcpy(pvt_cp, pvt, sz);

    int l = fst, r = lst;
    while (l <= r) {
        while ((od == ORDER_DIRECT && cmp(base + l * sz, pvt_cp) < 0) ||
               (od == ORDER_REVERSE && cmp(base + l * sz, pvt_cp) > 0)) l++;
        while ((od == ORDER_DIRECT && cmp(base + r * sz, pvt_cp) > 0) ||
               (od == ORDER_REVERSE && cmp(base + r * sz, pvt_cp) < 0)) r--;
        if (l <= r) {
            invert_mem_blocks(base + l * sz, base + r * sz, sz);
            l++;
            r--;
        }
    }
    free(pvt_cp);
    quick_split(base, fst, r, sz, cmp, od);
    quick_split(base, l, lst, sz, cmp, od);
}

static void process_quick(char *base, int cnt, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    quick_split(base, 0, cnt - 1, sz, cmp, od);
}

static void merge_segments(char *base, int lft, int md, int rgh, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    int tot = rgh - lft + 1;
    char *buf = malloc(tot * sz);
    if (!buf) return;

    int p1 = lft, p2 = md + 1, k = 0;
    while (p1 <= md && p2 <= rgh) {
        char *m1 = base + p1 * sz;
        char *m2 = base + p2 * sz;
        int val = cmp(m1, m2);
        if ((od == ORDER_DIRECT && val <= 0) || (od == ORDER_REVERSE && val >= 0)) {
            memcpy(buf + k * sz, m1, sz);
            p1++;
        } else {
            memcpy(buf + k * sz, m2, sz);
            p2++;
        }
        k++;
    }
    while (p1 <= md) {
        memcpy(buf + k * sz, base + p1 * sz, sz);
        p1++; k++;
    }
    while (p2 <= rgh) {
        memcpy(buf + k * sz, base + p2 * sz, sz);
        p2++; k++;
    }
    memcpy(base + lft * sz, buf, tot * sz);
    free(buf);
}

static void merge_split(char *base, int lft, int rgh, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    if (lft >= rgh) return;
    int mid = lft + (rgh - lft) / 2;
    merge_split(base, lft, mid, sz, cmp, od);
    merge_split(base, mid + 1, rgh, sz, cmp, od);
    merge_segments(base, lft, mid, rgh, sz, cmp, od);
}

static void process_merge(char *base, int cnt, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    merge_split(base, 0, cnt - 1, sz, cmp, od);
}

static void heapify_node(char *base, int cnt, int rt, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    int ext = rt;
    int lc = 2 * rt + 1;
    int rc = 2 * rt + 2;

    if (lc < cnt) {
        int val = cmp(base + lc * sz, base + ext * sz);
        if ((od == ORDER_DIRECT && val > 0) || (od == ORDER_REVERSE && val < 0)) ext = lc;
    }
    if (rc < cnt) {
        int val = cmp(base + rc * sz, base + ext * sz);
        if ((od == ORDER_DIRECT && val > 0) || (od == ORDER_REVERSE && val < 0)) ext = rc;
    }
    if (ext != rt) {
        invert_mem_blocks(base + rt * sz, base + ext * sz, sz);
        heapify_node(base, cnt, ext, sz, cmp, od);
    }
}

static void process_heap(char *base, int cnt, int sz, int (*cmp)(void *, void *), SORT_ORDER od) {
    int i = cnt / 2 - 1;
    while (i >= 0) {
        heapify_node(base, cnt, i, sz, cmp, od);
        i--;
    }
    i = cnt - 1;
    while (i > 0) {
        invert_mem_blocks(base, base + i * sz, sz);
        heapify_node(base, i, 0, sz, cmp, od);
        i--;
    }
}

int execute_array_sort(void *t_arr, int cnt, int sz, int (*cmp)(void *, void *), SORT_ALGORITHM al, SORT_ORDER od) {
    if (!t_arr) return STATUS_ERR_EMPTY_PTR;
    if (cnt < 0) return STATUS_ERR_INVALID_SIZE;
    if (sz <= 0) return STATUS_ERR_ELEM_WIDTH;
    if (!cmp) return STATUS_ERR_CALLBACK_NULL;
    if (cnt < 2) return STATUS_SUCCESS;

    char *b_ptr = (char *)t_arr;

    switch (al) {
        case ENGINE_ALG_BUBBLE:
            process_bubble(b_ptr, cnt, sz, cmp, od);
            break;
        case ENGINE_ALG_INSERTION:
            process_insertion(b_ptr, cnt, sz, cmp, od);
            break;
        case ENGINE_ALG_SELECTION:
            process_selection(b_ptr, cnt, sz, cmp, od);
            break;
        case ENGINE_ALG_COMB:
            process_comb(b_ptr, cnt, sz, cmp, od);
            break;
        case ENGINE_ALG_SHELL:
            process_shell(b_ptr, cnt, sz, cmp, od);
            break;
        case ENGINE_ALG_QUICK:
            process_quick(b_ptr, cnt, sz, cmp, od);
            break;
        case ENGINE_ALG_MERGE:
            process_merge(b_ptr, cnt, sz, cmp, od);
            break;
        case ENGINE_ALG_HEAP:
            process_heap(b_ptr, cnt, sz, cmp, od);
            break;
        default:
            return STATUS_ERR_UNKNOWN_METHOD;
    }
    return STATUS_SUCCESS;
}