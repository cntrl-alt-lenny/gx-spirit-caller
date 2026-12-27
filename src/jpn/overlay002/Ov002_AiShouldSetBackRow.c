#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern char data_ov002_022cf098[];
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountInHand(int, int);

int Ov002_AiShouldSetBackRow(int player, int checkHand) {
    int justSet = 0;
    int playerOffset;
    int i;
    char *monsterRow;
    Ov002CardWord *id;

    playerOffset = 0;
    if (Ov002_CountActiveCardsOf(player, MAGE_POWER, -1)) {
        return 1;
    }
    if (Ov002_CountActiveCardsOf(player, CATHEDRAL_OF_NOBLES, -1)) {
        return 1;
    }
    if (Ov002_CountActiveCardsOf(player, 0x1a6f, -1)) {
        return 1;
    }
    playerOffset = (player & 1) * sizeof(Ov002Player);
    monsterRow = (char *)&DUEL + playerOffset;
    id = (Ov002CardWord *)(monsterRow + 0x30);
    for (i = 0; i < MONSTER_SLOTS; i++, monsterRow += sizeof(Ov002Slot), id =
            (Ov002CardWord *)((char *)id + sizeof(Ov002Slot))) {
        if (*(unsigned short *)(monsterRow + 0x38) != 0) {
            continue;
        }
        switch (id->id) {
        case MORPHING_JAR:
            return 1;
        default:
            break;
        }
    }
    if (checkHand == 0) {
        return 0;
    }
    if (*(unsigned int *)(data_ov002_022cf098 + playerOffset) >= 7) {
        return 1;
    }
    if (Ov002_CountInHand(player, URIA_LORD_OF_SEARING_FLAMES)) {
        return 1;
    }
    {
        Ov002CardWord *backRowEntry;
        char *backRow;
        backRow = (char *)((unsigned int)(char *)&DUEL + playerOffset);
        backRowEntry = (Ov002CardWord *)(backRow + 0x94);
        backRow += 0x64;
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++, backRowEntry =
                (Ov002CardWord *)((char *)backRowEntry + sizeof(Ov002Slot)),
                backRow += sizeof(Ov002Slot)) {
            if (backRowEntry->id != 0 && *(unsigned short *)(backRow + 0x38) == 0 &&
                    (*(unsigned int *)(backRow + 0x40) >> 20 & 1)) {
                justSet++;
            }
        }
    }
    return justSet < 2;
}
