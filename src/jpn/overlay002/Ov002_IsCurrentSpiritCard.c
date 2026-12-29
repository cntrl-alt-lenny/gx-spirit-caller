#include "../game/save.h"
#include "../game/ov002_duel.h"

#include "../game/ov002_card_tables.h"

int Ov002_IsCurrentSpiritCard(int cardId) {
    int spiritNumber = (gSave.looks & 0x1f00000) >> 20;

    if (spiritNumber > 0 && gOv002_SpiritCardIds[spiritNumber - 1] == cardId) {
        return 1;
    }
    return 0;
}
