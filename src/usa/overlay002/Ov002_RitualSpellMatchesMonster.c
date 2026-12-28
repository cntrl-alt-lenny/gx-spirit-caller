#include "game/ov002_choice_ids.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effect.h"
#include "game/card_ids.h"

typedef struct {
    u32 id : 13;     /* the monster */
    u32 ritual : 13; /* the ritual card that summons it */
    u32 level : 6;
} Ritual;

/* Interior label at the first hand count. */
typedef struct {
    u32 handCount;
    char pad4[0x864];
} PlayerCount;

/* This load starts at the first slot's faceUp label. */
typedef struct {
    struct {
        u16 faceUp;
        char pad2[18];
    } slots[12];
    char padf0[0x778];
} FaceUpRow;
#define FACE_UP_ROW(side) ((FaceUpRow *)gOv002_Duel_SlotActive)[(side) & 1]

/* The start of an Ov002Effect, with the uses that a Ritual Summon has for its targets. */
typedef struct {
    u16 id;
    u16 player : 1;
    u16 : 15;
    u16 : 2;
    u16 blocked : 1;
    u16 : 13;
    u16 pad6;
    u16 ritualIndex;  /* the chosen entry of the table */
    u16 tributeCount; /* cards offered so far */
    u16 ownerMask;
} RitualRequest;

typedef struct {
    char pad0[0x48c];
    RitualRequest *request;
    char pad490[4];
    u32 start;
    u16 ring[128];
    char pad598[0x10];
    int state, remaining, minimum;
} RitualState;

enum {
    ZERA_THE_MANT = 0x110e,
    BLACK_LUSTER_SOLDIER = 0x1112,
    BLACK_LUSTER_RITUAL = 0x1244,
    ZERA_RITUAL = 0x1245,
    FORTRESS_WHALE_S_OATH = 0x1262,
    FORTRESS_WHALE = 0x1274,
    DARK_MAGIC_RITUAL = 0x1277,
    MAGICIAN_OF_BLACK_CHAOS = 0x1278,
    BLACK_ILLUSION_RITUAL = 0x12c2,
    THE_MASKED_BEAST = 0x13e6,
    CURSE_OF_THE_MASKED_BEAST = 0x13ef,
    MASK_OF_RESTRICT = 0x13f2,
    SHINATO_S_ARK = 0x1659,
    CONTRACT_WITH_THE_ABYSS = 0x1698,
    EARTH_CHANT = 0x1716,
    ELEMENTAL_MISTRESS_DORIADO = 0x18c7,
    DORIADO_S_BLESSING = 0x18ce,
    DEMISE_KING_OF_ARMAGEDDON = 0x19d5,
    END_OF_THE_WORLD = 0x19d9,
    SAMSARA = 0x19da,
};

Ritual gOv002_Rituals[29] = {
        {0x110a, 0x1247, 7},
        {ZERA_THE_MANT, ZERA_RITUAL, 8},
        {BLACK_LUSTER_SOLDIER, BLACK_LUSTER_RITUAL, 8},
        {0x1113, 0x1248, 6},
        {0x1263, 0x124a, 6},
        {0x1264, 0x124b, 6},
        {0x1266, 0x124d, 7},
        {0x126b, 0x125c, 7},
        {0x126c, 0x125a, 8},
        {0x1272, 0x125f, 7},
        {0x1273, 0x125e, 8},
        {FORTRESS_WHALE, FORTRESS_WHALE_S_OATH, 7},
        {0x1275, 0x1261, 6},
        {MAGICIAN_OF_BLACK_CHAOS, DARK_MAGIC_RITUAL, 8},
        {RELINQUISHED, BLACK_ILLUSION_RITUAL, 1},
        {THE_MASKED_BEAST, CURSE_OF_THE_MASKED_BEAST, 8},
        {0x1437, 0x1438, 8},
        {0x1441, 0x1442, 6},
        {0x15e0, 0x15e1, 4},
        {SHINATO_KING_OF_A_HIGHER_PLANE, SHINATO_S_ARK, 8},
        {0x1695, 0x1697, 7},
        {0x1696, 0x1699, 8},
        {0x18c6, 0x18cf, 8},
        {ELEMENTAL_MISTRESS_DORIADO, DORIADO_S_BLESSING, 3},
        {RUIN_QUEEN_OF_OBLIVION, END_OF_THE_WORLD, 8},
        {DEMISE_KING_OF_ARMAGEDDON, END_OF_THE_WORLD, 8},
        {0x1b4f, 0x1b55, 6},
        {0x1b50, 0x1b56, 6},
        {0, 0, 0},
};

extern RitualState gOv002_Chain;
extern PlayerCount gOv002_HandCounts[];
extern u16 gOv002_ExtraTargets[];

extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_ShowRitualTributePrompt(int text, int level);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern int Ov002_CardHasAttribute(int id, int attribute);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_FindInHandById(int player, int cardId);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern void Ov002_TributeHandCard(int player, int index, int flag);
extern int Ov002_TributeSlots(Ov002Effect *effect, int mask);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_StartKind9CardSelection(int filter);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int, int, int));
extern int Ov002_StartScreenCommand(int command, ...);

#define ROW(player) DUEL.players[(player) & 1]
#define HAND_CARDS(player) ROW(player).hand
#define RITUALS gOv002_Rituals
#define RITUAL_STATE gOv002_Chain
#define TRIBUTE_COPIES gOv002_ExtraTargets

int Ov002_CanCompleteRitualLevels(int *levels, int last, int remaining, int limit);
int Ov002_CanPerformRitualSummon(RitualRequest *request, int ritualIndex);

int Ov002_RitualSpellMatchesMonster(int spellId, int ritualIndex) {
    Ritual *ritual = &RITUALS[ritualIndex];
    if (spellId == (int)ritual->ritual) {
        return 1;
    }
    switch (spellId) {
    case CONTRACT_WITH_THE_ABYSS:
        return Ov002_CardHasAttribute((int)ritual->id, ATTR_DARK);
    case EARTH_CHANT:
        return Ov002_CardHasAttribute((int)ritual->id, 5);
    default:
        return 0;
    }
}

int Ov002_HasAllowedRitualMonsterInHand(int player, int ritualIndex) {
    u32 handIndex = 0;

    if (handIndex < gOv002_HandCounts[player & 1].handCount) {
        do {
            if (RITUALS[ritualIndex].id == ROW(player).hand[handIndex].id) {
                if (!Ov002_IsCardProhibited(ROW(player).hand[handIndex].id, -1)) {
                    return 1;
                }
            }
            handIndex++;
        } while (handIndex < ROW(player).handCount);
    }
    return 0;
}

int Ov002_SumRitualHandLevels(int player, int reservedId) {
    int sum = 0;
    u32 handIndex = 0;
    int id;
    Ov002CardWord *card;
    Ov002Player *row;

    /* Use the hand count label to preserve the register order. */
    if (handIndex <
            *(u32 *)((char *)gOv002_HandCounts + (player & 1) * (int)sizeof(Ov002Player))) {
        row = DUEL.players + (player & 1);
        card = row->hand;
        do {
            id = card->id;
            if (Card_IsMonster(id) != 0) {
                if (id == reservedId) {
                    reservedId = -1;
                } else {
                    sum += Ov002_GetHandCardLevel(player, COPY_AT(card));
                }
            }
            handIndex++;
            card++;
        } while (handIndex < row->handCount);
    }
    return sum;
}

int Ov002_SumRitualFieldLevels(int summoner) {
    int side;
    int slot;
    int sum = 0;
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (Ov002_CanTribute(summoner, side, slot) == 0) {
                continue;
            }
            if (Ov002_IsUnaffectedBySpell(side, slot, 0) != 0) {
                continue;
            }
            if (summoner != side && ROW(side).slots[slot].faceUp == 0) {
                continue;
            }
            sum += Ov002_GetSlotLevel(side, slot);
        }
    }
    return sum;
}

int Ov002_CanChooseRitualTribute(RitualRequest *request, int side, int area, int offset) {
    int copy;
    int reservedId = RITUALS[request->ritualIndex].id;
    int remaining = RITUAL_STATE.remaining;
    int chosenSlot;
    int limit = RITUAL_STATE.minimum;
    int level;
    int levelCount;
    int i, j, k;
    int levels[42];
    if (area == HAND) {
        Ov002CardWord *hand = ROW(side).hand;
        int cardId = hand[offset].id;
        copy = COPY(hand[offset]);
        level = Ov002_GetHandCardLevel(side, copy);
        if (side != request->player) {
            return 0;
        }
        if (request->tributeCount == 0) {
            if (Ov002_FindFreeMonsterZone(request->player) < 0) {
                return 0;
            }
        }
        if (Card_IsMonster(cardId) == 0) {
            return 0;
        }
        if (cardId == reservedId) {
            if (Ov002_CountInHand(side, (u16)cardId) < 2) {
                return 0;
            }
        }
    } else {
        if (area + offset <= LAST_MONSTER_SLOT) {
            Ov002CardWord *card = &ROW(side).slots[area + offset].card;
            copy = COPY_AT(card);
            level = Ov002_GetSlotLevel(side, area + offset);
            if (Ov002_CanTribute(request->player, side, area + offset) == 0) {
                return 0;
            }
            if (Ov002_IsUnaffectedBySpell(side, area + offset, 0) != 0) {
                return 0;
            }
            if (side != request->player) {
                if (FACE_UP_ROW(side).slots[area + offset].faceUp == 0) {
                    return 0;
                }
            }
            if (request->tributeCount == 0) {
                if (Ov002_FindFreeMonsterZone(request->player) < 0) {
                    if (side != request->player || Ov002_IsZoneUsable(side, area + offset) == 0) {
                        return 0;
                    }
                }
            }
        } else {
            return 0;
        }
    }
    if (level == 0) {
        return 0;
    }
    for (i = 0; i < request->tributeCount; i++) {
        if (copy == RITUAL_STATE.ring[(RITUAL_STATE.start + i) & 127]) {
            return 0;
        }
    }
    /* These three spells require the exact level total. */
    if (request->id == CONTRACT_WITH_THE_ABYSS || request->id == EARTH_CHANT ||
            request->id == END_OF_THE_WORLD) {
        limit = 1;
    }
    if (level >= remaining) {
        if (level < remaining + limit) {
            return 1;
        }
    }
    if (limit >= level) {
        limit = level;
    }
    remaining -= level;
    levelCount = 0;
    i = 0;
    if (i < gOv002_HandCounts[request->player & 1].handCount) {
        do {
            int cardId = ROW(request->player).hand[i].id;
            int handCopy;
            if (area == HAND && offset == i) {
                continue;
            }
            if (Card_IsMonster(cardId) == 0) {
                continue;
            }
            /* Keep one copy of the ritual monster in hand. */
            if (cardId == reservedId) {
                reservedId = -1;
                continue;
            }
            handCopy = COPY(ROW(request->player).hand[i]);
            for (j = 0; j < request->tributeCount; j++) {
                if (handCopy == RITUAL_STATE.ring[(RITUAL_STATE.start + j) & 127]) {
                    handCopy = 0;
                    break;
                }
            }
            if (handCopy != 0 && levelCount < 42) {
                levels[levelCount++] = Ov002_GetHandCardLevel(request->player, handCopy);
            }
        } while (++i < ROW(request->player).handCount);
    }
    chosenSlot = area + offset;
    for (j = 0; j < 2; j++) {
        for (k = 0; k < MONSTER_SLOTS; k++) {
            if (Ov002_CanTribute(request->player, j, k) == 0) {
                continue;
            }
            if (Ov002_IsUnaffectedBySpell(j, k, 0) != 0) {
                continue;
            }
            if (side == j && k == chosenSlot) {
                continue;
            }
            if (side != j && ROW(j).slots[k].faceUp == 0) {
                continue;
            }
            copy = COPY(ROW(j).slots[k].card);
            for (i = 0; i < request->tributeCount; i++) {
                if (copy == RITUAL_STATE.ring[(RITUAL_STATE.start + i) & 127]) {
                    copy = 0;
                    break;
                }
            }
            if (copy != 0 && levelCount < 42) {
                levels[levelCount++] = Ov002_GetSlotLevel(j, k);
            }
        }
    }
    return Ov002_CanCompleteRitualLevels(levels, levelCount - 1, remaining, limit);
}

/* Excess levels must be strictly less than the smallest tribute level.
 * With a limit of one, only an exact total succeeds. */
int Ov002_CanCompleteRitualLevels(int *levels, int last, int remaining, int limit) {
    if (last >= 0) {
        int upper = remaining + limit;
        do {
            int level = levels[last];
            if (level < remaining) {
                if (last != 0) {
                    int nextLimit = (limit < level) ? limit : level;
                    if (Ov002_CanCompleteRitualLevels(
                                levels, last - 1, remaining - level, nextLimit) != 0) {
                        return 1;
                    }
                }
            } else {
                if (level < upper) {
                    return 1;
                }
            }
            last--;
        } while (last >= 0);
    }
    return 0;
}

int Ov002_GetRitualMonsterAction(int player, int area, int handIndex) {
    int ritualIndex;
    if (player == RITUAL_STATE.request->player && area == HAND) {
        for (ritualIndex = 0; RITUALS[ritualIndex].id; ritualIndex++) {
            if (RITUALS[ritualIndex].id == ROW(player).hand[handIndex].id) {
                if (Ov002_CanPerformRitualSummon(RITUAL_STATE.request, ritualIndex) != 0) {
                    return PICK_TARGET_MASK;
                }
            }
        }
    }
    return 0;
}

int Ov002_GetRitualTributeAction(int player, int area, int offset) {
    return Ov002_CanChooseRitualTribute(RITUAL_STATE.request, player, area, offset) != 0
                   ? PICK_TARGET_MASK
                   : 0;
}

int Ov002_GetRemainingRitualLevel(void) {
    return RITUAL_STATE.remaining;
}

int Ov002_CanPerformRitualSummon(RitualRequest *request, int ritualIndex) {
    int side, reservedId, cardId, sum;
    int i, slot;
    if (Ov002_RitualSpellMatchesMonster(request->id, ritualIndex) == 0) {
        return 0;
    }
    if (Ov002_HasAllowedRitualMonsterInHand(request->player, ritualIndex) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(request->player, RITUALS[ritualIndex].id) == 0) {
        return 0;
    }
    request->ritualIndex = ritualIndex;
    RITUAL_STATE.remaining = RITUALS[ritualIndex].level;
    RITUAL_STATE.minimum = 0xff;
    if (Ov002_FindFreeMonsterZone(request->player) < 0) {
        for (i = 0; i < MONSTER_SLOTS; i++) {
            if (ROW(request->player).slots[i].card.id != 0) {
                if (Ov002_CanChooseRitualTribute(request, request->player, 0, i) != 0) {
                    if (Ov002_IsZoneUsable(request->player, i) != 0) {
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    if (request->id == CONTRACT_WITH_THE_ABYSS || request->id == EARTH_CHANT ||
            request->id == END_OF_THE_WORLD) {
        reservedId = RITUALS[ritualIndex].id;
        for (side = 0; side < 2; side++) {
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                if (ROW(side).slots[slot].card.id != 0) {
                    if (Ov002_CanChooseRitualTribute(request, side, 0, slot) != 0) {
                        return 1;
                    }
                }
            }
        }
        i = 0;
        if (i < gOv002_HandCounts[request->player & 1].handCount) {
            do {
                cardId = ROW(request->player).hand[i].id;
                if (Card_IsMonster(cardId) != 0) {
                    if (cardId == reservedId) {
                        reservedId = -1;
                    } else if (Ov002_CanChooseRitualTribute(request, request->player, HAND, i) !=
                               0) {
                        return 1;
                    }
                }
                i++;
            } while (i < ROW(request->player).handCount);
        }
    } else {
        sum = Ov002_SumRitualHandLevels(request->player, RITUALS[ritualIndex].id);
        sum += Ov002_SumRitualFieldLevels(request->player);
        return sum >= (int)RITUALS[ritualIndex].level;
    }
    return 0;
}

int Ov002_CanActivateRitualSummon(RitualRequest *request) {
    int ritualIndex;
    if (Ov002_CanSpecialSummon(request->player) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) != 0) {
        return 0;
    }
    for (ritualIndex = 0; RITUALS[ritualIndex].id; ritualIndex++) {
        if (Ov002_CanPerformRitualSummon(request, ritualIndex) != 0) {
            return 1;
        }
    }
    return 0;
}

enum {
    CHOOSE_MONSTER = 0x80,
    WAIT_FOR_MONSTER = 0x7f,
    BEGIN_TRIBUTES = 0x7e,
    CHOOSE_TRIBUTE = 0x7d,
    WAIT_FOR_TRIBUTE = 0x7c,
    PAY_TRIBUTES = 0x64,
    SUMMON_MONSTER = 0x63,
    CHECK_SHUFFLES = 0x62
};

int Ov002_ResolveRitualSummon(RitualRequest *request) {
    Ov002CardWord *hand;
    u32 handIndex;
    int id;
    int player;
    int result;
    int i;
    int index;
    int area;
    int level;
    int j;
    int side;
    int slotMask;
    if (request->blocked) {
        return 0;
    }
    switch (RITUAL_STATE.state) {
    case CHOOSE_MONSTER:
        RITUAL_STATE.remaining = 0;
        request->ownerMask = 0;
        if (Ov002_CanActivateRitualSummon(request) == 0) {
            return 0;
        }
        id = request->id;
        if (id == CONTRACT_WITH_THE_ABYSS || id == EARTH_CHANT || id == END_OF_THE_WORLD) {
            side = request->player;
            if (PLAYER_TYPE[side] == COMPUTER_PLAYER) {
                handIndex = 0;
                if (handIndex < gOv002_HandCounts[side & 1].handCount) {
                    do {
                        if (Ov002_GetRitualMonsterAction(side, HAND, handIndex) != 0) {
                            id = HAND_CARDS(request->player)[handIndex].id;
                            for (i = 0; RITUALS[i].id; i++) {
                                if (RITUALS[i].id == id) {
                                    request->ritualIndex = i;
                                }
                            }
                            return BEGIN_TRIBUTES;
                        }
                        handIndex++;
                        side = request->player;
                    } while (handIndex < ROW(side).handCount);
                }
            } else {
                Ov002_ShowPrompt(side, MSG_SUMMON_FROM_HAND);
                Ov002_StartKind9CardSelection((int)Ov002_GetRitualMonsterAction);
            }
            return WAIT_FOR_MONSTER;
        }
        for (i = 0; RITUALS[i].ritual; i++) {
            if (RITUALS[i].ritual == id) {
                request->ritualIndex = i;
                break;
            }
        }
        return BEGIN_TRIBUTES;
    case WAIT_FOR_MONSTER:
        if (Ov002_IsTargetPicked() != 0) {
            side = request->player;
            id = HAND_CARDS(side)[TURN.selectedIndex].id;
            for (i = 0; RITUALS[i].id; i++) {
                if (RITUALS[i].id == id) {
                    request->ritualIndex = i;
                }
            }
            return BEGIN_TRIBUTES;
        }
        return CHOOSE_MONSTER;
    case BEGIN_TRIBUTES:
        RITUAL_STATE.remaining = RITUALS[request->ritualIndex].level;
        RITUAL_STATE.minimum = 0xff;
        request->tributeCount = 0;
        if (PLAYER_TYPE[request->player] == 0) {
            Ov002_ShowRitualTributePrompt(0xcf, RITUAL_STATE.remaining);
        }
        return CHOOSE_TRIBUTE;
    case CHOOSE_TRIBUTE:
        side = request->player;
        if (PLAYER_TYPE[side] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(side, request->id, Ov002_GetRitualTributeAction);
        } else {
            Ov002_StartKind9CardSelection((int)Ov002_GetRitualTributeAction);
        }
        return WAIT_FOR_TRIBUTE;
    case WAIT_FOR_TRIBUTE:
        if (Ov002_IsTargetPicked() != 0) {
            area = TURN.selectedArea;
            if (area == HAND) {
                side = TURN.selectedPlayer;
                index = TURN.selectedIndex;
                level = Ov002_GetHandCardLevel(
                        request->player, COPY(HAND_CARDS(request->player)[index]));

                hand = HAND_CARDS(side);
                Ov002_StartScreenCommand(40, side, HAND, COPY(hand[index]));
                TRIBUTE_COPIES[(RITUAL_STATE.start + request->tributeCount) & 127] =
                        COPY(hand[index]);
                request->tributeCount++;
                request->ownerMask |= 1 << hand[index].player;
            } else {
                player = TURN.selectedPlayer;
                j = area + TURN.selectedIndex;
                level = Ov002_GetSlotLevel(player, j);

                Ov002_StartScreenCommand(40, player, j, COPY(ROW(player).slots[j].card));
                TRIBUTE_COPIES[(RITUAL_STATE.start + request->tributeCount) & 127] =
                        COPY(ROW(player).slots[j].card);
                request->tributeCount++;
                if (Card_IsToken(ROW(player).slots[j].card.id) == 0) {
                    request->ownerMask |= 1 << ROW(player).slots[j].card.player;
                }
            }
            result = RITUAL_STATE.remaining - level;
            if (result < 0) {
                result = 0;
            }
            RITUAL_STATE.remaining = result;
            RITUAL_STATE.minimum = level < RITUAL_STATE.minimum ? level : RITUAL_STATE.minimum;
            return RITUAL_STATE.remaining == 0 ? PAY_TRIBUTES : CHOOSE_TRIBUTE;
        }
        Ov002_StartScreenCommand(41, 0, 0, 0);
        RITUAL_STATE.remaining = RITUALS[request->ritualIndex].level;
        RITUAL_STATE.minimum = 0xff;
        request->tributeCount = 0;
        return CHOOSE_TRIBUTE;
    case PAY_TRIBUTES:
        slotMask = 0;
        for (j = 0; j < request->tributeCount; j++) {
            result = Ov002_FindCard(RITUAL_STATE.ring[(RITUAL_STATE.start + j) & 127]);
            i = (u8)((u16)result >> 8);
            if ((u32)i <= FIELD_SLOT) {
                slotMask |= 1 << (i + ((u8)result << 4));
            } else {
                Ov002_TributeHandCard((u8)result, (u16)((u32)result >> 16), 1);
            }
        }
        Ov002_TributeSlots((Ov002Effect *)request, slotMask);
        return SUMMON_MONSTER;
    case SUMMON_MONSTER:
        i = Ov002_FindInHandById(request->player, RITUALS[request->ritualIndex].id);
        side = request->player;
        func_ov002_0227acc8(side, &HAND_CARDS(side)[i], 1, 1);
        if (request->player == DUEL_INFO.localPlayer) {
            Ov002_AddToDuelRecord(0x24, 1);
        }
        return CHECK_SHUFFLES;
    case CHECK_SHUFFLES:
        if (Ov002_CountActiveCards(SAMSARA) != 0) {
            side = request->player;
            if (request->ownerMask & (1 << side)) {
                Ov002_QueueDeckShuffle(side);
            }
            side = 1 - request->player;
            if (request->ownerMask & (1 << side)) {
                Ov002_QueueDeckShuffle(side);
            }
        }
        return 0;
    default:
        return 0;
    }
}
