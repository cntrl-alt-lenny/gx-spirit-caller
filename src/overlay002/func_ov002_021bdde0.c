#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef unsigned short u16;
extern char data_ov002_022cf1ac[], data_ov002_022cf1a4[], data_ov002_022cf16c[], data_ov002_022cf1a8[];
struct Global { char pad[0x28]; int turn; };
extern struct Global gOv002_Battle;
struct Card { u32 id:13; u32 owner:1; u32 pad:8; u32 code:8; u32 rest:2; };
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsFieldSpell(int);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountMonsters(int);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountSlotEffects(int player, int slot, int effectId);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_CountOccupiedAttachments(int player, int targetSlot);
extern int Ov002_CountInGrave(int side, unsigned int id);
int func_ov002_021bdde0(int a, int b) {
    u32 row = b * 0x14;
    u32 off = (a & 1) * 0x868;
    u32 f = *(u32 *)(data_ov002_022cf1ac + off + row);
    if (((f >> 22) & 1) == 0) return 0;
    if (((f >> 23) & 1) == 0) {
        { u32 w = *(u16 *)(data_ov002_022cf1a4 + off + row); if ((w & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
            switch (Ov002_GetSlotCardId(a,b)) {
            case 0x174f: if (Ov002_IsFieldSpell(0x10f4) == 0) break;
            case 0x1411: case 0x170a: case 0x1723: case 0x18b9: case 0x18fc: case 0x1a62: return 0;
            case 0x14dc: case 0x1aec: case 0x1aed:
                if (Ov002_SlotHasEffect(a,b,Ov002_GetSlotCardId(a,b))) return 0;
                break;
            case 0x14d5: if (Ov002_CountMonsters(1-a)) return 0; break;
            case 0x19f8:
                if (Ov002_CountMonsters(1-a)) {
                    struct Card *p = (struct Card *)(data_ov002_022cf16c + off + 0x30 + row);
                    if (gOv002_Battle.turn == p->code * 2 + p->owner) return 0;
                }
                break;
            }
        }
        } if (Ov002_SlotHasEffectKind(a,b,0x16cb,4)) return 0;
        if (Ov002_CountEffectiveSlotLinksById(a,b,0x1661)) return 0;
        if (Ov002_SlotHasEffect(a,b,0x18cb)) return 0;
        if (Ov002_SlotHasEffect(a,b,0x19ab)) return 0;
    }
    if (Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x15ff)) return 0;
    if (Ov002_GetSlotCardId(a,b) == 0x18a6 && Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x195b)) {
        int n = Ov002_CountSlotEffects(a,b,0x18a6);
        return n >= Ov002_GetSlotEffectValue(a,b,0x195b);
    }
    f = *(u32 *)((u32)data_ov002_022cf1ac + off + row);
    { u32 w = *(u16 *)(data_ov002_022cf1a4 + off + row); if ((w & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
        switch (Ov002_GetSlotCardId(a,b)) {
        case 0x1505: case 0x1644: case 0x1958:
            return Ov002_GetSlotEffectValue(a,b,0x1505) == 0;
        case 0x186c: {
            int n = Ov002_CountSlotEffects(a,b,0x186c);
            return n >= Ov002_CountOccupiedAttachments(a,b) + 1;
        }
        case 0x19c1: {
            int n = Ov002_CountSlotEffects(a,b,0x19c1);
            return n >= Ov002_CountInGrave(a,0x19c1) + 1;
        }
        case 0x1a4e:
            if (Ov002_GetSlotEffectValue(a,b,0x1505) == 0) return 1;
            return (u32)Ov002_CountSlotEffects(a,b,0x1a4e) >= *(u32 *)(data_ov002_022cf1a8 + off + row);
        case 0x1a79:
            if (*(u32 *)(data_ov002_022cf1a8 + off + row)) return 0;
            break;
        }
    }
    } return 1;
}
