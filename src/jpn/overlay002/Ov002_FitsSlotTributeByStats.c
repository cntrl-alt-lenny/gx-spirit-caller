#include "../game/ov002_effect_steps.h"
#include "game/ov002_core.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Card_IsToken(int id), Card_IsArchfiend(int id);
extern unsigned int Ov002_CountSetBits(unsigned int bits);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
extern int Ov002_CountSlotsWhereExcept(void *effect, Ov002SlotTest test, int exceptLocation);
extern int Ov002_FitsSlotDestroyFaceUpTargetByRule(Ov002Effect *effect, int player,
        int targetSlot);
extern int Ov002_FitsSlotFaceUpMonsterForMassDestruction(Ov002Effect *effect, int player,
        int slot);
extern int Ov002_FitsSlotOwnFaceUpTargetByCardRule(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyMonsterTarget(Ov002Effect *effect, int player, int targetSlot);
extern int Ov002_FitsSlotDestroyOtherSpellTrap(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyOtherCardTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyOpposingMonsterTarget(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotTributeByStats(Ov002Effect *effect, int player, int slot) {
    int buf[11];
    unsigned short id;

    if (0x23 == effect->event) {
        return 1;
    }
    if (Ov002_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || SLOT(player, slot).faceUp != 0) {
            Ov002_ComputeCardStats(player, slot, (Ov002CardStats *)buf);
            id = effect->id;
            switch (id) {
            case CRUSH_CARD_VIRUS:
                return buf[5] <= 1000 && buf[2] == 2;
            case 0x14c5:
                if (buf[1] == 15) {
                    return Ov002_CountSlotsWhereExcept(effect,
                            Ov002_FitsSlotDestroyFaceUpTargetByRule,
                            (unsigned short)((unsigned char)player | ((unsigned char)slot <<
                            8))) > 0;
                }
                break;
            case BURST_BREATH:
                if (buf[1] == 1) {
                    effect->targets[0] = buf[5];
                    return Ov002_CountSlotsWhereExcept(effect,
                            Ov002_FitsSlotFaceUpMonsterForMassDestruction,
                            (unsigned short)((unsigned char)player | ((unsigned char)slot <<
                            8))) > 0;
                }
                break;
            case DE_SPELL_GERM_WEAPON:
                return Card_IsToken(SLOT(player, slot).card.id) == 0;
            case 0x169b:
                if (Card_IsArchfiend(buf[0])) {
                    return Ov002_CountSlotsWhereExcept(effect,
                            Ov002_FitsSlotOwnFaceUpTargetByCardRule,
                            (unsigned short)((unsigned char)player | ((unsigned char)slot <<
                            8))) > 0;
                }
                break;
            case 0x1702:
                return buf[1] == 10;
            case ORCA_MEGA_FORTRESS_OF_DARKNESS:
                if (buf[0] == TORPEDO_FISH) {
                    return Ov002_CountSlotsWhereExcept(effect, Ov002_FitsSlotDestroyMonsterTarget,
                            (unsigned short)((unsigned char)player | ((unsigned char)slot <<
                            8))) > 0;
                }
                if (buf[0] == CANNONBALL_SPEAR_SHELLFISH) {
                    return Ov002_CountSlotsWhere(effect, Ov002_FitsSlotDestroyOtherSpellTrap) > 0;
                }
                break;
            case 0x1753:
                if (buf[1] == 13) {
                    return Ov002_CountSlotsWhereExcept(effect, Ov002_FitsSlotDestroyOtherSpellTrap,
                            (unsigned short)((unsigned char)player | ((unsigned char)slot <<
                            8))) > 0;
                }
                break;
            case 0x1790:
                if (player != effect->player) {
                    return 0;
                }
                if (SLOT(player, slot).faceUp == 0) {
                    return 0;
                }
                return Ov002_SlotMatchesCardId(player, slot, id);
            case 0x1835:
                if (SLOT(player, slot).card.index * 2 + SLOT(player,
                        slot).card.player == effect->copy) {
                    return 0;
                }
                return buf[1] == 4;
            case 0x1855:
                return buf[4] <= 5;
            case DECK_DEVASTATION_VIRUS:
                return buf[5] >= 2000 && buf[2] == 2;
            case ELEMENTAL_BURST:
                if ((int)Ov002_CountSetBits(buf[3]) > 1) {
                    return 1;
                }
                switch (buf[2]) {
                case 3:
                case 4:
                case 5:
                case 6:
                    if (effect->targets[0] & (1 << buf[2])) {
                        return 0;
                    }
                    return 1;
                }
                break;
            case SPIRITUAL_WATER_ART_AOI:
                return Ov002_SlotHasAttribute(player, slot, 3);
            case SPIRITUAL_FIRE_ART_KURENAI:
                return Ov002_SlotHasAttribute(player, slot, 4);
            case SPIRITUAL_WIND_ART_MIYABI:
                return Ov002_SlotHasAttribute(player, slot, 6);
            case 0x1941:
                if (SLOT(player, slot).card.index * 2 + SLOT(player,
                        slot).card.player == effect->copy) {
                    return 0;
                }
                return buf[1] == 10;
            case BONDING_H2O:
                if (effect->targets[2] < 2) {
                    return Ov002_SlotMatchesCardId(player, slot, HYDROGEDDON);
                }
                return Ov002_SlotMatchesCardId(player, slot, OXYGEDDON);
            case ICARUS_ATTACK:
                if (buf[1] == 16) {
                    return Ov002_CountSlotsWhereExcept(effect, Ov002_FitsSlotDestroyOtherCardTarget,
                            (unsigned short)((unsigned char)player | ((unsigned char)slot <<
                            8))) >= 2;
                }
                break;
            case BIG_EVOLUTION_PILL:
                return buf[1] == 9;
            case EDGE_HAMMER:
                if (Ov002_SlotMatchesCardId(player, slot, ELEMENTAL_HERO_BLADEDGE)) {
                    return Ov002_CountSlotsWhereExcept(effect,
                            Ov002_FitsSlotDestroyOpposingMonsterTarget,
                            (unsigned short)((unsigned char)player | ((unsigned char)slot <<
                            8))) > 0;
                }
                break;
            case 0x1b1f:
                return Ov002_SlotMatchesCardId(player, slot, 0x19a7);
            }
        }
    }
    return 0;
}
