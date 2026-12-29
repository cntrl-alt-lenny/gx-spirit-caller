#include "../game/ov002_ai.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"

extern unsigned int Card_GetType(int id);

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
        if (Ov002_CountInDeckByType(player, CARD_TYPE_SPELL)) {
            return 1;
        }
    }
    if (traps > monsters || !Ov002_CountMonstersInDeck(player)) {
        return 2;
    }
    return 0;
}
