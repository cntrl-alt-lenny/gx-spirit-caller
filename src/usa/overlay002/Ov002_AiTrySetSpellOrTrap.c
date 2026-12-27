#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "game/ov002_decision_cards.h"

extern unsigned char data_ov002_022cf098[];

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Ov002_IsSpellTrapSetBlocked(int);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountSpellsAndTraps(int);
extern int Ov002_CountFreeSpellZones(int);
extern int func_ov002_021c9b08(int, int);
extern int func_ov002_021c9b68(int);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern int Ov002_AiPassesSetDuplicateCheck(int player, int id);
extern int Ov002_AiShouldUseHandCard(int player);

int Ov002_AiTrySetSpellOrTrap(int player) {
    int selectedIndex = -1;
    unsigned int i;
    int id;
    int offset;
    Ov002CardWord *card;
    char *row;
    int fallbackIndex = -1;

    if (Ov002_CountFreeSpellZones(player) >= 2 && func_ov002_021c9b68(player) != 0 &&
            Ov002_AiShouldUseHandCard(player) != 0) {
        offset = (player & 1) * sizeof(Ov002Player);
        i = 0;
        if (i < *(unsigned int *)(data_ov002_022cf098 + offset)) {
            row = (char *)&DUEL + offset;
            card = (Ov002CardWord *)(row + 0x120);
            do {
                id = card->id;
                if (Card_IsMonster(id) == 0 && func_ov002_021c9b08(player, id) != 0 &&
                        Ov002_AiPassesSetDuplicateCheck(player, id) != 0 &&
                        Ov002_IsSpellTrapSetBlocked(id) == 0) {
                    int preferred = 1;
                    if (Card_GetType(id) == CARD_TYPE_SPELL) {
                        if (Card_GetIcon(id) == 5 ||
                                Ov002_CountActiveCards(ANTI_SPELL_FRAGRANCE) != 0) {
                            preferred = 1;
                        } else {
                            preferred = 0;
                        }
                    }
                    if (player != card->player) {
                        preferred = 0;
                    }
                    switch (id) {
                    case BLACK_PENDANT:
                        preferred = 1;
                        break;
                    case CURSE_OF_FIEND:
                        preferred = 1;
                        break;
                    case SEBEK_S_BLESSING:
                        preferred = 0;
                        break;
                    case 0x1435:
                        preferred = 1;
                        break;
                    }
                    {
                        int accept = preferred;
                        fallbackIndex = i;
                        if (accept != 0) {
                            selectedIndex = i;
                            break;
                        }
                    }
                }
                card++;
                i++;
            } while (i < *(unsigned int *)(row + 0xc));
        }
        if (selectedIndex < 0 && fallbackIndex >= 0 && Ov002_CountSpellsAndTraps(player) == 0 &&
                *(unsigned int *)(data_ov002_022cf098 + offset) >= 5) {
            selectedIndex = fallbackIndex;
        }
        if (selectedIndex >= 0) {
            TURN.selectionPlayer = player;
            Ov002_RecordSelectedAction(player, HAND, selectedIndex, 7);
            TURN.actionRunning = 1;
            return 1;
        }
    }
    return 0;
}
