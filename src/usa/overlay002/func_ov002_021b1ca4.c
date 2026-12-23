#include "../game/ov002_duel.h"

extern char data_ov002_022cd314[];

extern void *func_ov002_0229cc4c(void *dst, int size);
void func_ov002_021b1ca4(int index) {
    unsigned int next;
    int i, j;
    char *q;
    next = data_ov002_022cf08c.nodes[index].next;
    func_ov002_0229cc4c(&data_ov002_022cf08c.nodes[index], 8);
    q = data_ov002_022cd314;
    i = 0;
    do {
        j = 0;
        do {
            if (index == data_ov002_022cf08c.players[i & 1].slots[j].chain) data_ov002_022cf08c.players[i & 1].slots[j].chain = (u16)next;
            j++;
        } while (j <= 11);
        if (index == *(u16 *)(q + 0xce)) *(u16 *)(q + 0xce) = (u16)next;
        i++;
        q += 0x14;
    } while (i < 2);
    for (j = 1; j < 256; j++) {
        if (index == data_ov002_022cf08c.records[j].unk2) data_ov002_022cf08c.records[j].unk2 = (u16)next;
    }
    for (j = 1; j < 256; j++) {
        if (index == data_ov002_022cf08c.nodes[j].next) data_ov002_022cf08c.nodes[j].next = (u16)next;
    }
}
