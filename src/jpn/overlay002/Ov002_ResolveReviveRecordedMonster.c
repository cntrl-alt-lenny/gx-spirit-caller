#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);

extern int Card_IsMonster(int id);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

int Ov002_ResolveReviveRecordedMonster(Ov002Effect *self, Ov002Effect *previous) {
    int location;
    unsigned int area;
    unsigned int gravePlayer;
    unsigned int graveIndex;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
        return 0;
    }
    location = Ov002_FindCard(self->value);
    area = ((unsigned short)location >> 8) & 0xff;
    gravePlayer = location & 0xff;
    graveIndex = (unsigned short)((unsigned int)location >> 16);

    if (area == GRAVE) {
        if (Card_IsMonster(gOv002_Duel.records[self->value].id) != 0) {
            if (Ov002_CanSpecialSummonFromGrave(self->player, gravePlayer, graveIndex) != 0) {
                Ov002Player *row = &gOv002_Duel.players[gravePlayer & 1];
                Ov002CardWord *grave = row->grave;
                Ov002_StartSpecialSummonAskPosition(self->player, &grave[graveIndex], 1,
                        (int)self->id << 16);
            }
        }
    }
    return 0;
}
