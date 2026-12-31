/* Differences from the European version: bonuses 21 and 24 are refused from result 10 on, there
 * from result 9 (a win on time, see Ov002_FinishTurn); and bonus 41 counts duel record 6, all the
 * battle damage in the opponent's turns, there record 5, the largest one. */
#include "../game/ov002_duel_info.h"
#include "../game/ov002_duel_labels.h"
#include "../game/ov002_values.h"
#include "../game/ov002_turn.h"
#include "game/ov002_extra_cards.h"
#include "../game/card_data.h"
#include "../game/ov002_records.h"
#include "../game/ov002_rewards.h"

/* One player's starting deck in DUEL_INFO, 0x108 bytes per player, seen from the start of DUEL_INFO.
 * DeckCards has the same lists, but a pointer to it moves the base of the loads and changes the
 * loop. The count labels address the first player directly. */
typedef struct {
    char pad0[0x14];
    u32 mainCount, sideCount, extraCount;
    u16 mainCards[95], extraCards[21];
} BonusDeck;

enum {
    BONUS_NO_MAIN_DECK_MONSTERS = 102, BONUS_OPPONENT_FORBIDDEN_CARD, BONUS_UNLIMITED_CARDS,
    BONUS_NO_DUPLICATES, BONUS_ONE_TYPE, BONUS_ONE_ATTRIBUTE, BONUS_ALL_LEVELS,
    BONUS_LEVEL_ONE, BONUS_NO_EFFECT_MONSTERS
};

extern int Duel_IsShadowDuel(void);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_GetDeckLimit(int id);
extern int Card_HasSameName(int first, int second);
extern int Card_IsMonster(int id);
extern int Card_IsEffectMonster(int id);
extern char gOv002_DuelInfo_ExtraDeckCount[];   /* of the first player's starting deck */
#include "../game/scene2d.h"

#define DECK_AT(offset) ((BonusDeck *)((char *)&DUEL_INFO + (offset)))
#define COUNT(sym) (*(u32 *)((char *)(sym) + offset))

int Ov002_GetDuelBonusCount(int bonus) {
    u32 cardCount, offset;

    switch (bonus) {
    case 1:
        return TURN.winner == WIN_LOCAL ? 0 : (int)TURN.turnCount + 1;
    case 4:
        if (Duel_IsShadowDuel() && TURN.linked == 0 && TURN.winner != WIN_OTHER) {
            return 1;
        }
        return 0;
    case 5:
        return TURN.linked;
    case 3: {
        int result = 0;
        int duelType = gSharedState.duelType;
        int ok = 1;
        if (duelType != 1 && duelType != 2) {
            ok = 0;
        }
        if (ok) {
            if (gSharedState.duelResult == WIN_LOCAL) {
                result = 1;
            }
        }
        return result;
    }
    case 8:
        if (TURN.lethalCard != OBELISK_THE_TORMENTOR && TURN.lethalCard != SLIFER_THE_SKY_DRAGON &&
                TURN.lethalCard != THE_WINGED_DRAGON_OF_RA) {
            break;
        }
        return 1;
    case 9:
        if (TURN.lethalCard != URIA_LORD_OF_SEARING_FLAMES &&
                TURN.lethalCard != HAMON_LORD_OF_STRIKING_THUNDER &&
                TURN.lethalCard != RAVIEL_LORD_OF_PHANTASMS) {
            break;
        }
        return 1;
    case 10:
        return DUEL_INFO.result == 3;
    case 11:
        return DUEL_INFO.result == 4;
    case 12:
        return DUEL.players[(DUEL_INFO.localPlayer ^ 1) & 1].failedDraw;
    case 13:
        return DUEL_INFO.result == 7;
    case 14:
        return DUEL_INFO.result == 6;
    case 15:
        return DUEL_INFO.result == 5;
    case 16:
        return TURN.lethalCard == SKULL_SERVANT;
    case 17:
        return DUEL_INFO.result == 8;
    case 18:
        return TURN.lethalCard == SPARKS;
    case 19:
        return (u32)((int)TURN.turnCount + 1) <= 5;
    case 22: {
        int lifePoints = DUEL.players[DUEL_INFO.localPlayer & 1].lifePoints;
        int r = 0;
        if (lifePoints > 1000) {
            return r;
        }
        if (lifePoints > 100) {
            r = 1;
        }
        return r;
    }
    case 23:
        return DUEL.players[DUEL_INFO.localPlayer & 1].lifePoints <= 100;
    case 24:
        if (DUEL_INFO.result >= 10) {
            return 0;
        }
        return !Ov002_GetDuelRecord(0x36);
    case 25:
        return Ov002_GetDuelRecord(0x13) >= 20000;
    case 27: {
        u32 deckCount = DUEL.players[DUEL_INFO.localPlayer & 1].deckCount;
        int r = 0;
        if (deckCount > 5) {
            return r;
        }
        if (deckCount) {
            r = 1;
        }
        return r;
    }
    case 28:
        return DUEL.players[DUEL_INFO.localPlayer & 1].deckCount == 0;
    case 29:
        if (Ov002_GetDuelRecord(0x1f) >= 50) {
            return 50;
        }
        return Ov002_GetDuelRecord(0x1f);
    case 30:
        if (Ov002_GetDuelRecord(0x21) >= 50) {
            return 50;
        }
        return Ov002_GetDuelRecord(0x21);
    case 31:
        return !Ov002_GetDuelRecord(0x39);
    case 32:
        return !Ov002_GetDuelRecord(0x3a);
    case 33:
        return Ov002_GetDuelRecord(0x23);
    case 34:
        return Ov002_GetDuelRecord(0x24);
    case 35:
        return Ov002_GetDuelRecord(0x18);
    case 36:
        return !Ov002_GetDuelRecord(0x19);
    case 55:
        return Ov002_GetDuelRecord(0x3b);
    case 38:
        return Ov002_GetDuelRecord(0);
    case 39: {
        int recordCount = Ov002_GetDuelRecord(3);
        if (recordCount > Ov002_GetDuelRecord(1)) {
            return Ov002_GetDuelRecord(3);
        }
        return Ov002_GetDuelRecord(1);
    }
    case 40:
        return Ov002_GetDuelRecord(0x14);
    case 41:
        return Ov002_GetDuelRecord(6);
    case 45:
        return Ov002_GetDuelRecord(0xf);
    case 46:
        return Ov002_GetDuelRecord(0xd);
    case 37:
        return Ov002_GetDuelRecord(0x25);
    case 47:
        return Ov002_GetDuelRecord(0x26);
    case 48:
        return Ov002_GetDuelRecord(0x28);
    case 49:
        return Ov002_GetDuelRecord(0x29);
    case 50:
        return Ov002_GetDuelRecord(0x2b);
    case 51:
        return Ov002_GetDuelRecord(0x34);
    case 52:
        if (Ov002_GetDuelRecord(0x2e) >= 50) {
            return 50;
        }
        return Ov002_GetDuelRecord(0x2e);
    case 53:
        return Ov002_GetDuelRecord(0x31);
    case 54:
        return Ov002_GetDuelRecord(0x32);
    case 21:
        if (DUEL_INFO.result >= 10) {
            return 0;
        }
        return TURN.turnPlayer != DUEL_INFO.localPlayer;
    case 42:
        return Ov002_GetDuelRecord(0x37);
    case 43:
        if (DUEL_INFO.result != 1) {
            return 0;
        }
        if (Ov002_GetDuelRecord(4) > 0 && Ov002_GetDuelRecord(2) == 0) {
            return 1;
        }
        return 0;
    case 44:
        if (DUEL_INFO.result != 1) {
            return 0;
        }
        if (Ov002_GetDuelRecord(2) > 0 && Ov002_GetDuelRecord(4) == 0) {
            return 1;
        }
        return 0;
    case 20:
        if (DUEL_INFO.result != 1) {
            return 0;
        }
        return Ov002_GetDuelRecord(0x38);
    case 56:
        return Ov002_GetDuelRecord(0x3c);
    case 57:
        return Ov002_GetDuelRecord(0x3d);
    case BONUS_NO_MAIN_DECK_MONSTERS: {
        u32 i;
        offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
        if (COUNT(gOv002_DuelInfo_ExtraDeckCount) != 0) {
            return 0;
        }
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; i < cardCount; i++) {
            if (Card_IsMonster(DECK_AT(offset)->mainCards[i])) {
                return 0;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->mainCount;
        }
        return 1;
    }
    case BONUS_OPPONENT_FORBIDDEN_CARD: {
        u32 i;
        u32 offset;
        u32 cardCount;
        int player = DUEL_INFO.localPlayer;
        offset = player * (int)sizeof(BonusDeck);
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; i < cardCount; i++) {
            if (Card_GetDeckLimit(DECK_AT(offset)->mainCards[i]) == 0) {
                return 0;
            }
            player = DUEL_INFO.localPlayer;
            offset = player * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->mainCount;
        }
        offset = (player ^ 1) * (int)sizeof(BonusDeck);
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; i < cardCount; i++) {
            if (Card_GetDeckLimit(DECK_AT(offset)->mainCards[i]) == 0) {
                return 1;
            }
            offset = (DUEL_INFO.localPlayer ^ 1) * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->mainCount;
        }
        return 0;
    }
    case BONUS_UNLIMITED_CARDS: {
        u32 i;
        offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; i < cardCount; i++) {
            if (Card_GetDeckLimit(DECK_AT(offset)->mainCards[i]) != 3) {
                return 0;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->mainCount;
        }
        return 1;
    }
    case BONUS_NO_DUPLICATES: {
        int i;
        int id;
        int j;
        BonusDeck *deck;
        u32 offset;
        u32 cardCount;
        offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
        cardCount = COUNT(gOv002_DuelInfo_ExtraDeckCount);
        for (i = 0; (u32)i < cardCount; i++) {
            deck = DECK_AT(offset);
            id = deck->extraCards[i];
            for (j = i + 1; (u32)j < cardCount; j++) {
                if (Card_HasSameName(id, deck->extraCards[j])) {
                    return 0;
                }
                offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
                deck = DECK_AT(offset);
                cardCount = deck->extraCount;
            }
        }
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; (u32)i < cardCount; i++) {
            id = DECK_AT(offset)->mainCards[i];
            for (j = i + 1; (u32)j < cardCount; j++) {
                if (Card_HasSameName(id, DECK_AT(offset)->mainCards[j])) {
                    return 0;
                }
                offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
                cardCount = DECK_AT(offset)->mainCount;
            }
        }
        return 1;
    }
    case BONUS_ONE_TYPE: {
        u32 type = 0;
        int count = 0;
        u32 i;
        u16 id;
        offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
        cardCount = COUNT(gOv002_DuelInfo_ExtraDeckCount);
        for (i = 0; i < cardCount; i++) {
            id = DECK_AT(offset)->extraCards[i];
            if (Card_IsMonster(id)) {
                if (type == 0) {
                    type = Card_GetType(id);
                } else if (type != Card_GetType(id)) {
                    return 0;
                }
                count++;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->extraCount;
        }
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; i < cardCount; i++) {
            id = DECK_AT(offset)->mainCards[i];
            if (Card_IsMonster(id)) {
                if (type == 0) {
                    type = Card_GetType(id);
                } else if (type != Card_GetType(id)) {
                    return 0;
                }
                count++;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->mainCount;
        }
        return count >= 8;
    }
    case BONUS_ONE_ATTRIBUTE: {
        u32 attribute = 0;
        int count = 0;
        u32 i;
        u16 id;
        offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
        cardCount = COUNT(gOv002_DuelInfo_ExtraDeckCount);
        for (i = 0; i < cardCount; i++) {
            id = DECK_AT(offset)->extraCards[i];
            if (Card_IsMonster(id)) {
                if (attribute == 0) {
                    attribute = Card_GetAttribute(id);
                } else if (attribute != Card_GetAttribute(id)) {
                    return 0;
                }
                count++;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->extraCount;
        }
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; i < cardCount; i++) {
            id = DECK_AT(offset)->mainCards[i];
            if (Card_IsMonster(id)) {
                if (attribute == 0) {
                    attribute = Card_GetAttribute(id);
                } else if (attribute != Card_GetAttribute(id)) {
                    return 0;
                }
                count++;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->mainCount;
        }
        return count >= 8;
    }
    case BONUS_ALL_LEVELS: {
        int levels = 0;
        u32 i;
        offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
        cardCount = COUNT(gOv002_DuelInfo_ExtraDeckCount);
        for (i = 0; i < cardCount; i++) {
            levels |= 1 << Card_GetLevel(DECK_AT(offset)->extraCards[i]);
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->extraCount;
        }
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; i < cardCount; i++) {
            levels |= 1 << Card_GetLevel(DECK_AT(offset)->mainCards[i]);
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->mainCount;
        }
        return (levels >> 1) == 0xfff;
    }
    case BONUS_LEVEL_ONE: {
        int count = 0;
        u32 i;
        int level;
        offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
        cardCount = COUNT(gOv002_DuelInfo_ExtraDeckCount);
        for (i = 0; i < cardCount; i++) {
            level = Card_GetLevel(DECK_AT(offset)->extraCards[i]);
            if (level > 1) {
                return 0;
            }
            if (level == 1) {
                count++;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->extraCount;
        }
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; i < cardCount; i++) {
            level = Card_GetLevel(DECK_AT(offset)->mainCards[i]);
            if (level > 1) {
                return 0;
            }
            if (level == 1) {
                count++;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->mainCount;
        }
        return count >= 8;
    }
    case BONUS_NO_EFFECT_MONSTERS: {
        u32 i;
        offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
        cardCount = COUNT(gOv002_DuelInfo_ExtraDeckCount);
        for (i = 0; i < cardCount; i++) {
            if (Card_IsEffectMonster(DECK_AT(offset)->extraCards[i])) {
                return 0;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->extraCount;
        }
        cardCount = COUNT(gOv002_DuelInfo_StartingDecks);
        for (i = 0; i < cardCount; i++) {
            if (Card_IsEffectMonster(DECK_AT(offset)->mainCards[i])) {
                return 0;
            }
            offset = DUEL_INFO.localPlayer * (int)sizeof(BonusDeck);
            cardCount = DECK_AT(offset)->mainCount;
        }
        return 1;
    }
    case 26: {
        int lifePoints = DUEL.players[DUEL_INFO.localPlayer & 1].lifePoints;
        int result = 1;
        if (lifePoints != 5730 && lifePoints != 573) {
            result = 0;
        }
        return result;
    }
    case 88:
        return Ov002_GetDuelRecord(0x3e);
    }
    if (bonus >= 0x3a && bonus <= 0x65) {
        return Ov002_IsDuelBonusCardKnown(gOv002_DuelBonusCardIds[bonus - 0x3a]);
    }
    return 0;
}
