#include "../game/ov002_turn.h"

extern int Ov002_FindLastInGraveById(int player, int);
extern int Ov002_CheckPackedEffectActivation(unsigned int packed, unsigned int value, int extra);

int Ov002_CanActivateGraveEffectById(int player, int cardId) {
    u32 trigger = (player << 31) & 0x80000000;
    int graveIndex;
    Ov002CardWord *card;
    trigger |= (0x400000 | (GRAVE << 16));
    trigger |= (u16)cardId;
    graveIndex = Ov002_FindLastInGraveById(player, cardId);
    if (graveIndex < 0) {
        return 0;
    }
    card = &DUEL.players[player & 1].grave[graveIndex];
    return Ov002_CheckPackedEffectActivation(trigger, (u16)COPY_AT(card), 0);
}
