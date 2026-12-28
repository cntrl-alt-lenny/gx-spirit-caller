#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Card_IsHarpie(int id);
extern int Ov002_CountInDeck(int player, int cardId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpSlotMatches(int player, int cardId);
extern int Ov002_CountSlotMatches(int player, int cardId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*test)(int cardId));
extern int Ov002_CountMonstersWithFilters(int side, int x, int y);
extern int Ov002_CountMonstersByFaceAndPosition(int player, u16 faceUp, u16 battlePosition);
extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);
extern int Ov002_CountSetSpellTraps(int player);
extern int Ov002_CountInGraveByType(int player, int type);
extern int Ov002_IsFieldSpell(int cardId);
extern int Ov002_IsEquipCardAt(int player, int slot, int id);
extern int Ov002_CountInGrave(int side, u32 id);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern s32 Ov002_HasFaceUpNonLightMonster(s32 player);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiHasCardInDeckHandGraveOrField(int player, int cardId);
extern int Ov002_AiHasCardInHandOrField(int player, int cardId);

int Ov002_AiShouldKeepCard(int player, int priority, int id) {
    switch (id) {
    case RIGHT_LEG_OF_THE_FORBIDDEN_ONE:
    case LEFT_LEG_OF_THE_FORBIDDEN_ONE:
    case RIGHT_ARM_OF_THE_FORBIDDEN_ONE:
    case LEFT_ARM_OF_THE_FORBIDDEN_ONE:
    case EXODIA_THE_FORBIDDEN_ONE:
        return Ov002_AiHasCardInDeckHandGraveOrField(player, EXODIA_NECROSS) == 0;
    case OBELISK_THE_TORMENTOR:
    case SLIFER_THE_SKY_DRAGON:
    case THE_WINGED_DRAGON_OF_RA:
    case VICTORY_DRAGON:
    case 0x1725:
    case 0x1729:
    case 0x1985:
    case 0x1986:
    case 0x1b2e:
    case 0x1b2f:
        return 1;
    }
    /* Discards use priority 1. The first summon pass also checks priority 2. */
    if (priority > 0) {
        switch (id) {
        case DARK_HOLE:
        case RAIGEKI:
        case SWORDS_OF_REVEALING_LIGHT:
        case HARPIES_FEATHER_DUSTER:
        case RELINQUISHED:
        case TOON_WORLD:
        case MONSTER_REBORN:
        case POT_OF_GREED:
        case CHANGE_OF_HEART:
        case MAGIC_JAMMER:
        case SEVEN_TOOLS_OF_THE_BANDIT:
        case MIRROR_FORCE:
        case HEAVY_STORM:
        case SNATCH_STEAL:
        case DESTINY_BOARD:
        case EXCHANGE_OF_THE_SPIRIT:
            return 1;
        case CYBER_JAR:
            if (Ov002_AiCompareBoards(player) > 0) {
                return 1;
            }
            break;
        case SANGAN:
        case WITCH_OF_THE_BLACK_FOREST:
            if (priority == 1) {
                return 1;
            }
            break;
        case NIGHT_ASSAILANT:
            if (DUEL.phase == END_PHASE) {
                return 1;
            }
            break;
        case WINGED_KURIBOH_LV10:
            if (Ov002_CountInDeck(player, id) == 0 && Ov002_CountSlotMatches(player,
                    TRANSCENDENT_WINGS) != 0) {
                return 1;
            }
            break;
        case SPIRIT_MESSAGE_I:
        case SPIRIT_MESSAGE_N:
        case SPIRIT_MESSAGE_A:
        case SPIRIT_MESSAGE_L:
            if (Ov002_CountInDeck(player, id) == 0 && Ov002_CountInHand(player, id) <= 1) {
                return 1;
            }
            break;
        }
    }
    if (priority > 1) {
        switch (id) {
        case KURIBOH:
            return Ov002_AiHasCardInHandOrField(player, MULTIPLY) == 0;
        case COPYCAT:
        case DARK_JEROID:
            return Ov002_CountMonstersWithFilters(1 - player, 1, 0) == 0;
        case WEATHER_REPORT: {
            int result = 0;
            int other = 1 - player;
            if (Ov002_CountActiveCardsOf(other, SWORDS_OF_REVEALING_LIGHT, -1) == 0) {
                int count = Ov002_CountInHand(other, SWORDS_OF_REVEALING_LIGHT);
                if (count + Ov002_CountInGrave(other, SWORDS_OF_REVEALING_LIGHT) > 0) {
                    result = 1;
                }
            }
            return result;
        }
        case DRAGON_PIPER: {
            int result = 0;
            int other = 1 - player;
            if (Ov002_CountActiveCardsOf(other, DRAGON_CAPTURE_JAR, -1) == 0) {
                int count = Ov002_CountInHand(other, DRAGON_CAPTURE_JAR);
                if (count + Ov002_CountInGrave(other, DRAGON_CAPTURE_JAR) > 0) {
                    result = 1;
                }
            }
            return result;
        }
        case MAGICIAN_OF_FAITH:
            return Ov002_CountInGraveByType(player, CARD_TYPE_SPELL) == 0;
        case MASK_OF_DARKNESS:
            return Ov002_CountInGraveByType(player, CARD_TYPE_TRAP) == 0;
        case TRAP_MASTER:
        case PRINCESS_OF_TSURUGI:
        case GREENKAPPA:
            return Ov002_CountSetSpellTraps(1 - player) == 0;
        case 0x12a8:
        case THE_LEGENDARY_FISHERMAN:
        case CANNONBALL_SPEAR_SHELLFISH:
        case TORPEDO_FISH:
            if (Ov002_IsFieldSpell(UMI) == 0) {
                int count = Ov002_CountInHand(player, UMI);
                if (count + Ov002_CountInGrave(player, UMI) > 0) {
                    return 1;
                }
            }
            return 0;
        case 0x1129:
        case 0x1133:
        case 0x1134:
        case JINZO_7:
        case 0x118e:
        case 0x1221:
            return Ov002_CountActiveCards(GRAVITY_BIND) == 0;
        case TIME_WIZARD:
            return Ov002_AiCompareBoards(player) > 0;
        case MYSTICAL_BEAST_SERKET:
            return Ov002_CountFaceUpCardsOf(player, CATHEDRAL_OF_NOBLES) == 0;
        case EXILED_FORCE:
        case ZABORG_THE_THUNDER_MONARCH:
            return Ov002_CountMonsters(1 - player) == 0;
        case ASURA_PRIEST:
            return Ov002_CountMonsters(1 - player) == 1;
        case 0x158b:
            return Ov002_CountSlotMatches(player, id) > 0;
        case GRANMARG_THE_ROCK_MONARCH: {
            int result = 0;
            int other = 1 - player;
            if (!Ov002_CountMonstersByFaceAndPosition(other, result, 1)) {
                if (!Ov002_CountSpellsAndTrapsWithFilters(other, result, 1, 1)) {
                    result = 1;
                }
            }
            return result;
        }
        case NIGHT_ASSAILANT:
            return Ov002_CountInGrave(player, NIGHT_ASSAILANT) > 0;
        case HAND_OF_NEPHTHYS:
            return Ov002_CountMonsters(player) == 0;
        case AMEBA:
            return Ov002_AiHasCardInHandOrField(player, CREATURE_SWAP) == 0;
        case CYBER_RAIDER: {
            int i;
            int other = 1 - player;
            Ov002Slot *slot = &DUEL.players[other & 1].slots[FIRST_BACK_ROW];
            for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++, slot++) {
                if (Ov002_IsEquipCardAt(other, i, slot->card.id) != 0) {
                    return 0;
                }
            }
            slot = &DUEL.players[player & 1].slots[FIRST_BACK_ROW];
            for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++, slot++) {
                if (Ov002_IsEquipCardAt(player, i, slot->card.id) != 0) {
                    return 1;
                }
            }
            break;
        }
        case THUNDER_NYAN_NYAN:
            if (Ov002_HasFaceUpNonLightMonster(player) != 0) {
                return 1;
            }
            break;
        case GREEN_GADGET:
            if (Ov002_CountSlotMatches(player, GREEN_GADGET) != 0 && (Ov002_CountInHand(player,
                    RED_GADGET) != 0 || Ov002_CountInHand(player, YELLOW_GADGET) != 0)) {
                return 1;
            }
            break;
        case DES_FROG:
            return Ov002_CountInGrave(player, T_A_D_P_O_L_E) == 0;
        case 0x1526:
            if (Ov002_CountMonstersWithFilters(1 - player, 1, 0) < 2 &&
                    Ov002_AiCompareBoards(player) > 0) {
                return 1;
            }
            return 0;
        case WROUGHTWEILER:
            return Ov002_CountInGrave(player, POLYMERIZATION) == 0;
        case 0x1914:
            if (Ov002_CountFaceUpSlotMatches(0, 0x1784) == 0 && Ov002_CountFaceUpSlotMatches(1,
                    0x1784) == 0) {
                return 1;
            }
            return 0;
        case CYBER_DRAGON:
            return Ov002_CountMonsters(player) > 0;
        case PROTO_CYBER_DRAGON:
            if (Ov002_CountInHand(player, CYBER_DRAGON) == 0 && Ov002_CountSlotMatches(player,
                    CYBER_DRAGON) == 0 && Ov002_AiHasCardInHandOrField(player, 0x19b5) == 0 &&
                    Ov002_CountSlotMatches(player, THE_LIGHT_HEX_SEALED_FUSION) == 0) {
                return 1;
            }
            return 0;
        case 0x1a1e:
            return Ov002_CountFaceUpMonstersWhere(player, Card_IsHarpie) == 0;
        case CYBERDARK_HORN:
        case CYBERDARK_EDGE:
        case CYBERDARK_KEEL:
            if (Ov002_CountInHand(player, id) <= 1 && Ov002_CountListableCards(player, id,
                    0) == 0) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
