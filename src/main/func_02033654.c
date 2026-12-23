/* func_02033654 — count nonzero results over a counted array */

#include <nitro/dwc_friend.h>

typedef struct {
    unsigned char _e[0xc];   /* element stride 0xc */
} Elem_02033654;

typedef struct {
    unsigned char _pad_00[0xe7c];
    Elem_02033654 *base;     /* +0xe7c */
    unsigned char _pad_e80[0xeac - 0xe80];
    int n;                   /* +0xeac */
} Obj_02033654;

int func_02033654(Obj_02033654 *p)
{
    int i;
    int count = 0;
    for (i = 0; i < p->n; i++) {
        if (DWC_IsValidFriendData(&p->base[i]))
            count++;
    }
    return count;
}
