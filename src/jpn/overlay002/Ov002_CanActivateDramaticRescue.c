#include "../game/ov002_duel.h"

typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
struct node { char pad[6]; u16 count:8; u16 other:8; u16 arr8[5]; u16 f18; };
typedef struct { char pad[0x494]; unsigned int index:7; unsigned int rest:25; } State;
extern State data_ov002_022ce1a8;
extern u16 data_ov002_022ce640[];

extern int Ov002_CanActivateSummonFromHandList(S021ff3bc *effect, int context);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsAmazoness(int id);
int Ov002_CanActivateDramaticRescue(S021ff3bc *p, struct node *n) {
    int i;
    if (!n) return 0;
    data_ov002_022ce640[data_ov002_022ce1a8.index] = 0;
    if (!Ov002_CanActivateSummonFromHandList(p, (int)n)) return 0;
    for (i = 0; i < n->count; i++) {
        int pair = Ov002_GetTargetSlot(n, i);
        unsigned int index = (u8)((u16)pair >> 8);
        if (index <= 4) {
            int side = (u8)pair;
            if (data_ov002_022cf08c.players[side & 1].slots[index].active) {
                if (Card_IsAmazoness(Ov002_GetSlotCardId(side, index))) return 1;
            }
        }
    }
    return 0;
}
