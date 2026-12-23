/* func_ov006_021b80dc: rebuild one filtered card list. Collects the active
 * filter conditions of list `index` into a bitmask, then copies every source
 * entry that passes func_ov006_021b9900 and stores the new count. Return 1. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { u16 id; u8 count; u8 pad; } Entry;
typedef struct {
    char pad0[0x62a0];
    Entry all0[0x5f0];      /* 0x62a0 */
    Entry all1[0x80];       /* 0x7a60 */
    Entry all2[0x80];       /* 0x7c60 */
    Entry all3[0x80];       /* 0x7e60 */
    Entry all4[0x40];       /* 0x8060 */
    u16 allCount[5];        /* 0x8160 */
    u16 allTotal[5];        /* 0x816a */
    char pad8174[0x64];
    Entry shown0[0x5f0];    /* 0x81d8 */
    char pad9998[0x17c0];
    Entry shown1[0x80];     /* 0xb158 */
    char padb358[0x400];
    Entry shown2[0x80];     /* 0xb758 */
    char padb958[0x400];
    Entry shown3[0x80];     /* 0xbd58 */
    char padbf58[0x400];
    Entry shown4[0x40];     /* 0xc358 */
    char padc458[0x200];
    u16 shownCount[5];      /* 0xc658 */
} CardLists;
extern int func_ov006_021b9900(int index, int id);
extern u16 data_ov006_0224f2c0[];
extern short data_ov006_0224f2e0[][7];

int func_ov006_021b80dc(CardLists *self, int index) {
    int i;
    int count;
    int n;
    short *conditions;
    Entry *src;
    Entry *dst;

    switch (index) {
    case 0:
        dst = self->shown0;
        src = self->all0;
        break;
    case 1:
        dst = self->shown1;
        src = self->all1;
        break;
    case 2:
        dst = self->shown2;
        src = self->all2;
        break;
    case 3:
        dst = self->shown3;
        src = self->all3;
        break;
    case 4:
        dst = self->shown4;
        src = self->all4;
        break;
    }

    count = self->allCount[index];
    conditions = data_ov006_0224f2e0[index];
    data_ov006_0224f2c0[1] = 0;
    for (i = 0; i < 7; i++) {
        if (conditions[i] >= 0)
            data_ov006_0224f2c0[1] |= 1 << i;
    }

    n = 0;
    for (i = 0; i < count; i++, src++) {
        if (func_ov006_021b9900(index, src->id)) {
            dst->id = src->id;
            dst->count = src->count;
            dst++;
            n++;
        }
    }
    self->shownCount[index] = n;
    return 1;
}
