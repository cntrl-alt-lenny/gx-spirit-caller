#include "../game/ov002_duel.h"
#include "game/ov002_core.h"

extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern u32 Ov002_GetFieldSpellStatChanges(Ov002CardStats *card, int side, int index, int other, int slot);
extern u32 Ov002_GetStatChangesFromSlots0To9(Ov002CardStats *stats, int sourcePlayer,
        int sourceSlot, int player, int slot);
int Ov002_GetSlotRelationKind(Ov002CardStats *ctx, int side, int slot, int other, int index) {
    int n = gOv002_Duel.players[side & 1].slots[slot].chain;
    while (n) {
        Ov002Node *p = &gOv002_Duel.nodes[n];
        int b;
        int pair = (p->pair & 0xffff);
        int a = (u8)pair;
        b = (u8)((u16)pair >> 8);
        n = p->next;
        switch(p->kind) {
        case 10: case 11: case 12: case 13:
            if (other == a && index == b) return 1;
            break;
        case 6: case 7:
            if (other == a && index == b) {
                switch (Ov002_GetSlotCardId(a,b)) {
                case 0x1280: case 0x128a: case 0x1743: return 4;
                case 0xff9: return 5;
                case 0x1a7c: if(p->unk2) return 5; break;
                }
                if (Card_GetIcon(gOv002_Duel.players[a & 1].slots[b].card.id) == 4) return 2;
                else return 6;
            }
            break;
        }
    }
    if (slot < 5 && gOv002_Duel.players[side & 1].slots[slot].active) {
        u32 f = gOv002_Duel.players[other & 1].slots[index].flags;
        u32 h = gOv002_Duel.players[other & 1].slots[index].active;
        if ((h & ~((f >> 6)&1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
            if (index == 10) {
                if (Ov002_GetFieldSpellStatChanges(ctx,other,index,side,slot)) return 3;
            } else {
                if (Ov002_GetStatChangesFromSlots0To9(ctx,other,index,side,slot)) return 5;
                if (Ov002_IsCardActiveAt(other,index,0x1905)) {
                    if (side != other || slot != index) return 5;
                }
            }
        }
    }
    return 0;
}
