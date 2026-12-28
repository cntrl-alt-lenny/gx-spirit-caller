#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_tables.h"

enum { DESTINY_HERO_DIAMOND_DUDE = 0x1a04 };

extern int Ov002_FindInGrave(int player, int copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern u32 Ov002_CountCardsInArea(u32 side, int kind);
extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 copy, int value);
extern int Ov002_TriggerAreaEffectById(int player, unsigned int cardId);

/* Lists the cards of `area` that can act now. While an event above the phase events is
 * pending, only cards 0x1aac and 0x1b2c of the table are offered. */
void Ov002_ListCardsForAvailableAreaActions(int player, int unusedCard, int area) {
    int list[32];               /* row of the table, or minus a copy number */
    int count = 0;
    int blocked = 0;
    unsigned i;

    for (i = 0; i < EFFECTS.eventCount; i++) {
        if (EFFECTS.events[i] > EVENT_END_PHASE) {
            blocked = 1;
        }
    }
    for (i = 0; i < 27; i++) {
        if (area == gOv002_AreaActions[i].area) {
            int id = gOv002_AreaActions[i].card;
            if (!blocked || id == 0x1aac || id == 0x1b2c) {
                if (gOv002_AreaActions[i].canRun(player, id)) {
                    list[count++] = i;
                }
            }
        }
    }
    if (DUEL.turnPlayer == player &&
            (DUEL.phase == MAIN_PHASE_1 || DUEL.phase == MAIN_PHASE_2) &&
            !blocked && area == GRAVE) {
        i = DUEL.players[player & 1].slots[PLAYER_EFFECTS].chain;
        if (i) {
            /* from here on `blocked` holds the player and event bits of a trigger word */
            blocked = (((u32)player << 31) & 0x80000000) | 0x464e0000;
            do {
                Ov002Node *node = &DUEL.nodes[i];
                i = node->next;
                if (node->kind == 1 && node->effectId == DESTINY_HERO_DIAMOND_DUDE &&
                        node->parameter == 0) {
                    int copy = node->value;
                    if (Ov002_FindInGrave(player, copy) >= 0) {
                        if (Ov002_CheckPackedEffectActivation(
                                    blocked | (u16)(int)DUEL.records[copy].id, (u16)copy, 0)) {
                            list[count++] = -copy;
                        }
                    }
                }
            } while (i);
        }
    }
    {
        int k;
        for (k = 0; k < count; k++) {
            int row = list[k];
            if (row < 0) {
                int graveIndex = Ov002_FindInGrave(player, -row);
                CARD_LIST.cards[CARD_LIST.count] =
                        *(Ov002CardWord *)Ov002_GetCardWord(player, area, graveIndex);
                CARD_LIST.areaAndOrder[CARD_LIST.count] = area;
                CARD_LIST.count += CARD_LIST.count < 255;
            } else {
                int id = gOv002_AreaActions[row].card;
                if (gOv002_AreaActions[row].run != Ov002_TriggerAreaEffectById) {
                    int j;
                    for (j = Ov002_CountCardsInArea(player, area) - 1; j >= 0; j--) {
                        if (id == Ov002_GetRawCardIdAt(player, area, j)) {
                            CARD_LIST.cards[CARD_LIST.count] =
                                    *(Ov002CardWord *)Ov002_GetCardWord(player, area, j);
                            CARD_LIST.areaAndOrder[CARD_LIST.count] = area;
                            CARD_LIST.count += CARD_LIST.count < 255;
                        }
                    }
                } else {
                    Ov002CardWord card = {0};
                    card.id = id;
                    card.player = player;
                    CARD_LIST.cards[CARD_LIST.count] = card;
                    CARD_LIST.areaAndOrder[CARD_LIST.count] = 16;
                    CARD_LIST.count += CARD_LIST.count < 255;
                }
            }
        }
    }
}
