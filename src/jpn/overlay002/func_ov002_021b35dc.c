#include "../game/ov002_duel.h"

extern char data_ov002_022cd314[];

u16 func_ov002_021b35dc(int a, int b)
{
    int i;
    u16 cur;
    char *p = data_ov002_022cd314;
    for (i = 0; i < 2; i++, p += 0x14) {
        cur = *(u16 *)(p + 0xce);
        if (cur != 0) {
            do {
                Ov002Node *rec = &data_ov002_022cf08c.nodes[cur];
                cur = rec->next;
                if (rec->kind >= 6) {
                    int f0 = rec->pair;
                    u8 side = f0;
                    u8 slot = f0 >> 8;
                    if (side == a && slot == b) {
                        int x, y;
                        if (i == 0) {
                            x = *(int *)data_ov002_022cd314;
                            y = *(int *)(data_ov002_022cd314 + 0x1c);
                        } else {
                            x = *(int *)(data_ov002_022cd314 + 4);
                            y = *(int *)(data_ov002_022cd314 + 0x20);
                        }
                        return (u8)x | ((u8)y << 8);
                    }
                }
            } while (cur != 0);
        }
    }
    return 0xffff;
}
