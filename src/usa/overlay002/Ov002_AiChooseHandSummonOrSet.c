#include "../game/ov002_prediction.h"
#include "../game/ov002_selection.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);
extern int Ov002_AiChooseHandMonsterPosition(int player, int cardId, int faceUp,
        int defaultPosition);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern int Card_GetFlipKind(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);

void Ov002_AiChooseHandSummonOrSet(int player) {
    u32 i;
    int id, summonMask, setMonster;

    AI_STATE.player = player;
    i = 0;
    if (i < DUEL.players[player & 1].handCount) {
        do {
            id = DUEL.players[player & 1].hand[i].id;
            switch (id) {
            case OBELISK_THE_TORMENTOR:
            case SLIFER_THE_SKY_DRAGON:
            case THE_WINGED_DRAGON_OF_RA:
            case MOISTURE_CREATURE:
            case GILFORD_THE_LIGHTNING:
            case DARK_DREADROUTE:
                summonMask = Ov002_GetNormalSummonOrSetMaskByMode(player, COPY(DUEL.players[player &
                        1].hand[i]), 1, data_ov002_022cd220.option);
                if (summonMask) {
                    setMonster = Ov002_AiChooseHandMonsterPosition(player, id, 0, 0);
                    if (setMonster) {
                        if (!(summonMask & SET_MONSTER_MASK)) {
                            setMonster = 0;
                        }
                    }
                    if (!setMonster) {
                        if (!(summonMask & NORMAL_SUMMON_MASK)) {
                            setMonster = 1;
                        }
                    }
                    Ov002_RecordSelectedAction(player, HAND, i, setMonster ? 6 : 4);
                    return;
                }
                break;
            }
            i++;
        } while (i < DUEL.players[player & 1].handCount);
    }
    i = 0;
    if (i < DUEL.players[player & 1].handCount) {
        do {
            if (Card_GetFlipKind(DUEL.players[player & 1].hand[i].id)) {
                summonMask = Ov002_GetNormalSummonOrSetMaskByMode(player, COPY(DUEL.players[player &
                        1].hand[i]), 1, data_ov002_022cd220.option);
                if (summonMask & SET_MONSTER_MASK) {
                    Ov002_RecordSelectedAction(player, HAND, i, 6);
                    return;
                }
            }
            i++;
        } while (i < DUEL.players[player & 1].handCount);
    }
    {
        int cardId, mask;
        Ov002CardWord *entry;
        Ov002Player *state;
        u32 j;
        j = 0;
        if (j < DUEL.players[player & 1].handCount) {
            state = &DUEL.players[player & 1];
            entry = state->hand;
            do {
                cardId = entry->id;
                if ((int)Card_GetLevel(cardId) >= 5) {
                    mask = Ov002_GetNormalSummonOrSetMaskByMode(player, COPY_AT(entry), 1,
                            data_ov002_022cd220.option);
                    if (mask) {
                        setMonster = Ov002_AiChooseHandMonsterPosition(player, cardId, 0, 0);
                        if (setMonster) {
                            if (!(mask & SET_MONSTER_MASK)) {
                                setMonster = 0;
                            }
                        }
                        if (!setMonster) {
                            if (!(mask & NORMAL_SUMMON_MASK)) {
                                setMonster = 1;
                            }
                        }
                        Ov002_RecordSelectedAction(player, HAND, j, setMonster ? 6 : 4);
                        return;
                    }
                }
                j++;
                entry++;
            } while (j < state->handCount);
        }
    }
    {
        int cardId, mask;
        Ov002CardWord *entry;
        Ov002Player *state;
        u32 j;
        j = 0;
        if (j < DUEL.players[player & 1].handCount) {
            state = &DUEL.players[player & 1];
            entry = state->hand;
            do {
                cardId = entry->id;
                if (Card_IsMonster(cardId)) {
                    mask = Ov002_GetNormalSummonOrSetMaskByMode(player, COPY_AT(entry), 1,
                            data_ov002_022cd220.option);
                    if (mask) {
                        setMonster = Ov002_AiChooseHandMonsterPosition(player, cardId, 0, 0);
                        if (setMonster) {
                            if (!(mask & SET_MONSTER_MASK)) {
                                setMonster = 0;
                            }
                        }
                        if (!setMonster) {
                            if (!(mask & NORMAL_SUMMON_MASK)) {
                                setMonster = 1;
                            }
                        }
                        Ov002_RecordSelectedAction(player, HAND, j, setMonster ? 6 : 4);
                        return;
                    }
                }
                j++;
                entry++;
            } while (j < state->handCount);
        }
    }
}
