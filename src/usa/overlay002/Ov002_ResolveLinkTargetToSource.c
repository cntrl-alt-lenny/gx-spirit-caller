#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern void Ov002_RequestChangeControl(int player, int slot);

int Ov002_ResolveLinkTargetToSource(Ov002Effect *effect) {
    int pair;
    int side;
    int slot;
    Ov002Slot *row = DUEL.players[effect->player & 1].slots;

    if (effect->copy != COPY(row[effect->slot].card)) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &pair)) {
        side = pair & 0xff;
        slot = (u8)((u16)pair >> 8);
        if (Ov002_EffectStillFitsSlot(effect, side, slot)) {
            int mode = 6;
            switch (effect->id) {
            case SHADOW_SPELL:
            case BATTLE_SCARRED:
            case NINJITSU_ART_OF_DECOY:
            case SHATTERED_AXE:
            case RARE_METALMORPH:
            case 0x1a9c:
                mode = 7;
                break;
            }
            Ov002_QueueAddSlotEffect(side, slot, (u16)((u8)effect->player | ((u8)effect->slot <<
                    8)), (u16)((u8)(mode & 0xf) | 0x10), 0);
            if (effect->id == 0x1a9c && side != effect->player) {
                if (!Ov002_IsSlotUnaffectedByEffect(effect, side, slot)) {
                    if (Ov002_CanChangeControl(side, slot, effect->id)) {
                        Ov002_RequestChangeControl(side, slot);
                    }
                }
            }
            return 0;
        }
    }
    return 0;
}
