#include "../game/ov002_ai.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CountMonstersInDeck(int idx);
extern int func_ov002_021ba574(unsigned int, unsigned int);

int Ov002_AiChooseDeckCardKind(unsigned int player) {
    unsigned int i;
    int monsters = 0;
    int spells = 0;
    int traps = 0;
    int id;
    Ov002CardWord *entry;

    i = 0;
    if (DUEL.players[player & 1].graveCount > i) {
        entry = DUEL.players[player & 1].grave;
        do {
            id = entry->id;
            if (Card_IsMonster(id)) {
                monsters++;
            } else if (Card_GetType(id) == CARD_TYPE_SPELL) {
                spells++;
            } else {
                traps++;
            }
            i++;
            entry++;
        } while (i < DUEL.players[player & 1].graveCount);
    }
    if (spells > monsters && spells >= traps) {
        if (func_ov002_021ba574(player, CARD_TYPE_SPELL)) {
            return 1;
        }
    }
    if (traps > monsters || !Ov002_CountMonstersInDeck(player)) {
        return 2;
    }
    return 0;
}
