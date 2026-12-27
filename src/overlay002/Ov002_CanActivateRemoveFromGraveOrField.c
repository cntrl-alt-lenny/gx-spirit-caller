#include "game/ov002_areas.h"

/* Ov002_CanActivateRemoveFromGraveOrField: gate chain on a0's bit0, then dispatch:
 * Ov002_CanRemoveFromGrave(bit0,bit0) must pass, Ov002_CanActivateOncePerTurn(a0,a1)
 * must pass, then Ov002_SlotHasEffect(bit0,0xb,0x14a0) selects between
 * Ov002_CountMonsters(bit0) > 1 and Ov002_CountListableCards(bit0,val0,0) > 0.
 */
typedef unsigned short u16;

struct SA0 {
    u16 val0;
    u16 bit0 : 1;
};

extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CanActivateOncePerTurn(struct SA0 *effect, int arg);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountMonsters(int bit0);
extern int Ov002_CountListableCards(int player, u16 card, int filter);

int Ov002_CanActivateRemoveFromGraveOrField(struct SA0 *a0, int a1) {
    if (Ov002_CanRemoveFromGrave(a0->bit0, a0->bit0) == 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(a0, a1) == 0) {
        return 0;
    }

    if (Ov002_SlotHasEffect(a0->bit0, PLAYER_EFFECTS, 0x14a0) != 0) {
        return Ov002_CountMonsters(a0->bit0) > 1 ? 1 : 0;
    }

    return Ov002_CountListableCards(a0->bit0, a0->val0, 0) > 0 ? 1 : 0;
}
