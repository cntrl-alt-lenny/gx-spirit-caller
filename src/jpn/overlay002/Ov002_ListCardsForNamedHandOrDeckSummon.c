#include "../game/ov002_effect_steps.h"

extern int Card_HasSameName(int first, int second);
extern int Card_ListNamedSummonTargets(int card, int *out);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

/* Lists the cards in the hand and the deck with a name that the effect may summon. For Level Up!
 * and 0x19d8 the filter is the card that is replaced. */
void Ov002_ListCardsForNamedHandOrDeckSummon(int player, int effectId, int filter) {
    int candidates[2] = {0, 0};
    u32 i;

    switch (effectId) {
    case TIME_WIZARD:
        candidates[0] = DARK_SAGE;
        break;
    case ELEGANT_EGOTIST:
        candidates[0] = HARPIE_LADY;
        candidates[1] = HARPIE_LADY_SISTERS;
        break;
    case 0x1529:
        candidates[0] = 0x1534;
        break;
    case 0x15e0:
        candidates[0] = BLUE_EYES_WHITE_DRAGON_0FA7;
        break;
    case 0x1642:
        candidates[0] = 0x1643;
        break;
    case 0x165a:
        candidates[0] = 0x1644;
        break;
    case SAGES_STONE:
        candidates[0] = DARK_MAGICIAN;
        break;
    case 0x1741:
        candidates[0] = 0x173d;
        break;
    case THE_FIRST_SARCOPHAGUS:
        candidates[0] = SPIRIT_OF_THE_PHARAOH;
        break;
    case 0x17d1:
        candidates[0] = 0x1822;
        break;
    case 0x17c5:
        candidates[0] = 0x17c5;
        break;
    case 0x17c9:
        candidates[0] = 0x17c9;
        break;
    case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
        candidates[0] = HORUS_THE_BLACK_FLAME_DRAGON_LV6;
        break;
    case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
        candidates[0] = HORUS_THE_BLACK_FLAME_DRAGON_LV8;
        break;
    case 0x17d5:
        candidates[0] = 0x17d6;
        break;
    case MYSTIC_SWORDSMAN_LV2:
        candidates[0] = MYSTIC_SWORDSMAN_LV4;
        break;
    case MYSTIC_SWORDSMAN_LV4:
        candidates[0] = MYSTIC_SWORDSMAN_LV6;
        break;
    case ARMED_DRAGON_LV3:
        candidates[0] = ARMED_DRAGON_LV5;
        break;
    case ARMED_DRAGON_LV5:
        candidates[0] = ARMED_DRAGON_LV7;
        break;
    case LEVEL_UP:
        Card_ListNamedSummonTargets(filter, candidates);
        break;
    case SILENT_SWORDSMAN_LV3:
        candidates[0] = SILENT_SWORDSMAN_LV5;
        break;
    case SILENT_SWORDSMAN_LV5:
        candidates[0] = SILENT_SWORDSMAN_LV7;
        break;
    case SILENT_MAGICIAN_LV4:
        candidates[0] = SILENT_MAGICIAN_LV8;
        break;
    case 0x1822:
        candidates[0] = 0x185e;
        break;
    case HAND_OF_NEPHTHYS:
        candidates[0] = SACRED_PHOENIX_OF_NEPHTHYS;
        break;
    case 0x185e:
        candidates[0] = 0x18af;
        break;
    case 0x187e:
        candidates[0] = 0x186b;
        break;
    case 0x18a3:
        candidates[0] = 0x18a4;
        break;
    case TRANSCENDENT_WINGS:
        candidates[0] = WINGED_KURIBOH_LV10;
        break;
    case DES_FROG:
        candidates[0] = DES_FROG;
        break;
    case 0x19b5:
        candidates[0] = 0x19a8;
        break;
    case 0x19d8:
        switch (filter) {
        case WHITE_MAGICIAN_PIKERU:
            candidates[0] = 0x19cd;
            break;
        case EBON_MAGICIAN_CURRAN:
            candidates[0] = 0x19ce;
            break;
        }
        break;
    case CLOCK_TOWER_PRISON:
        candidates[0] = DESTINY_HERO_DREADMASTER;
        break;
    case MACRO_COSMOS:
        candidates[0] = HELIOS_THE_PRIMORDIAL_SUN;
        break;
    case CHRYSALIS_DOLPHIN:
        candidates[0] = NEO_SPACIAN_AQUA_DOLPHIN;
        break;
    case CONTACT:
        candidates[0] = NEO_SPACIAN_AQUA_DOLPHIN;
        break;
    case 0x1ad6:
        candidates[0] = 0x1ad7;
        break;
    case 0x1ad7:
        candidates[0] = 0x1ad8;
        break;
    case 0x1adc:
        candidates[0] = 0x1add;
        break;
    case 0x1add:
        candidates[0] = 0x1ade;
        break;
    }
    for (i = 0; i < DUEL.players[player & 1].handCount; i++) {
        int id = DUEL.players[player & 1].hand[i].id;

        if ((Card_HasSameName(candidates[0], id) || Card_HasSameName(candidates[1], id)) &&
                Ov002_IsSummonTypeAndAttributeAllowed(player, id)) {
            Ov002_AddToCardList(player, HAND, i);
        }
    }
    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        int id = DUEL.players[player & 1].deck[i].id;

        if ((Card_HasSameName(candidates[0], id) || Card_HasSameName(candidates[1], id)) &&
                Ov002_IsSummonTypeAndAttributeAllowed(player, id)) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
}
