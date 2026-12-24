#include "../game/ov002_duel.h"

struct NodeA { u16 f0; u16 side:1; u16 rest:15; u16 f4; u16 cnt:8; u16 hi:8; };

extern int data_ov002_022cd444[];
extern unsigned short Ov002_GetTargetSlot(void *node, int idx);
extern int Ov002_GetTargetCopy(void *node, int idx);
extern unsigned int Card_GetType(int id);

int Ov002_AiRepliesWithGraverobber(struct NodeA *a, struct NodeA *b) {
    int i;
    if (!b)
        return 0;
    if (b->side == a->side)
        return 0;
    for (i = 0; i < b->cnt; i++) {
        int v = Ov002_GetTargetSlot(b, i);
        u16 w = v;
        int hi = (w >> 8) & 0xff;
        if ((v & 0xff) != a->side && hi == 0xe) {
            int r = Ov002_GetTargetCopy(b, i);
            if (Card_GetType(data_ov002_022cf08c.records[r].id) == 0x16) {
                data_ov002_022cd444[4] = r;
                return 1;
            }
        }
    }
    return 0;
}
