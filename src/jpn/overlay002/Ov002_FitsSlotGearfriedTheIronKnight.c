#include "../game/ov002_duel.h"

typedef struct {
    char pad0[4];
    unsigned short pad4:6;
    unsigned short target:9;
    unsigned short pad5:1;
    char pad6[14];
    unsigned int loc:16;
    unsigned int pad16:16;
} Card;

extern int func_ov002_021c1fa4(Card *card, int side, int slot, int check);
extern int Ov002_FindSlotByCopy(int target);
extern int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player,
        int targetSlot);
int Ov002_FitsSlotGearfriedTheIronKnight(Card *p, int player, int idx) {
    int loc;
    int result;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    if (idx < 5) return 0;
    if (func_ov002_021c1fa4(p, player, idx, 0) == 0) return 0;
    loc = p->loc;
    if (player != (loc & 0xff)) return 0;
    if (idx != ((loc >> 8) & 0xff)) return 0;
    result = Ov002_FindSlotByCopy(p->target);
    if (result < 0) return 0;
    return Ov002_HasAttachmentFromSlot(player, idx, result & 0xff, ((unsigned short)result >> 8) & 0xff) != 0;
}
