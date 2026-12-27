#include "../game/ov002_effect_steps.h"

extern int func_ov002_021c22cc(int player, int index);
extern int Ov002_SlotHasAttribute(int, int, int bit);
extern int Ov002_SlotMatchesCardId(int, int, int);
extern unsigned int Card_GetType(int id);
extern int Card_IsRoid(int id);
extern int func_0202f3bc(int card);

int Ov002_FitsSlotOwnFaceUpMonsterByRule(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x17e1:
        if (func_ov002_021c22cc(player, slot) == 0) {
            return 0;
        }
        {
            Ov002Slot *s = &SLOT(player, slot);
            if (COPY(s->card) == effect->copy) {
                return 0;
            }
        }
        return Ov002_SlotHasAttribute(player, slot, 4);
    case TRICKYS_MAGIC_4:
        if (func_ov002_021c22cc(player, slot) == 0) {
            return 0;
        }
        return Ov002_SlotMatchesCardId(player, slot, THE_TRICKY);
    case 0x1938:
        if (Ov002_GetSlotType(player, slot) != 15) {
            return 0;
        }
        if (effect->targets[0] != 0) {
            Ov002Effect equip;
            int *words = (int *)&equip;
            words[0] = 0;
            words[1] = 0;
            words[2] = 0;
            words[3] = 0;
            words[4] = 0;
            words[5] = 0;
            equip.player = (u16)player;
            equip.slot = HAND;
            equip.id = effect->targets[0];
            equip.copy = effect->targets[1];
            equip.category = 0;
            if (Ov002_MeetsEquipRules(&equip, player, slot) != 1) {
                return 0;
            }
        }
        return 1;
    case ROLL_OUT:
        if (effect->unk7) {
            Ov002Effect equip;
            int *words = (int *)&equip;
            words[0] = 0;
            words[1] = 0;
            words[2] = 0;
            words[3] = 0;
            words[4] = 0;
            words[5] = 0;
            equip.player = (u16)player;
            equip.slot = HAND;
            equip.id = DUEL.records[effect->targets[1]].id;
            equip.copy = effect->targets[1];
            equip.category = 0;
            if (Ov002_MeetsEquipRules(&equip, player, slot) != 1) {
                return 0;
            }
        }
        return 1;
    case SUPERCHARGE:
        if (Card_GetType(SLOT(player, slot).card.id) == 7) {
            if (Card_IsRoid(Ov002_GetSlotCardId(player, slot)) != 0) {
                return 1;
            }
        }
        return 0;
    case CONTACT:
        return func_0202f3bc(Ov002_GetSlotCardId(player, slot));
    }
    return 1;
}
