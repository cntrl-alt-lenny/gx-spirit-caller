#include "game/ov002_areas.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 w0;
    u16 bit0 : 1;
    u16 pad1 : 13;
    u16 bit14 : 1;
    u16 pad15 : 1;
} S021ff3bc;
typedef struct { u32 id : 13; u32 rest : 19; } Entry;
extern int Card_IsMonster(int id);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov002_FindCard(int copy);
extern int Ov002_HasFaceUpToonWorld(int arg);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);

int Ov002_CanActivateReviveStoredMonster(S021ff3bc *p, int arg) {
    int found;
    u32 packed;
    int idx, kind, side;
    Entry *entry;
    found = Ov002_GetSlotEffectValue(p->bit0, PLAYER_EFFECTS, 0x1415);
    if (Ov002_CanActivateSpecialSummonWithFreeZone(p, arg) == 0) return 0;
    if (found >= 0) {
        packed = Ov002_FindCard(found);
        idx = (u16)(packed >> 16);
        side = (unsigned char)packed;
        kind = (unsigned char)((u16)packed >> 8);
        entry = Ov002_GetCardWord(side, kind, idx);
        if (kind != 0xe) return 0;
        if (Card_IsMonster(entry->id) != 0) {
            if (func_ov002_021c33e4(p->bit0, side, idx) != 0) {
                if (Card_IsToon(entry->id) == 0 || Card_IsSpecialSummonOnly(entry->id) == 0 || Ov002_HasFaceUpToonWorld(p->bit0) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}


