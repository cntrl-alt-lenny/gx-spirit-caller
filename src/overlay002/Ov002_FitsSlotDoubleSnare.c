/* Ov002_FitsSlotDoubleSnare: resolve an id via Ov002_GetSlotCardId(player,idx),
 * guard on the per-player d0650-style head table (cf1a4, stride 0x868/20),
 * feed the id through Ov002_IsDoubleSnareTargetId and Card_IsMonster; the
 * Card_IsMonster result must agree with (idx < 5) to continue, then a
 * chain of self/player/idx gate checks (021c1ef0, 021c1e44, 021c2084).
 */
#include "game/ov002_effect_steps.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsDoubleSnareTargetId(int id);
extern int Card_IsMonster(int id);
extern char gOv002_Duel_SlotActive[];

int Ov002_FitsSlotDoubleSnare(Ov002Effect *effect, int player, int idx) {
    int id = Ov002_GetSlotCardId(player, idx);

    if (id == 0)
        return 0;
    if (*(unsigned short *)(gOv002_Duel_SlotActive + (player & 1) * 0x868 + idx * 20) == 0)
        return 0;
    if (Ov002_IsDoubleSnareTargetId(id) == 0)
        return 0;

    if (Card_IsMonster(id) != 0) {
        if (idx >= 5)
            return 0;
    } else {
        if (idx < 5)
            return 0;
    }

    if (Ov002_CanTargetSlot(effect, player, idx) == 0)
        return 0;
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0)
        return 0;

    return Ov002_CanEffectDestroySlot(effect, player, idx, 1) != 0;
}
