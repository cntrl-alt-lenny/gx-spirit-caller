#include "game/ov002_areas.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern u32 Ov002_FindCard(u32 copy);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartOptionalGraveSummonAndMarkUse(Ov002Effect *self, Ov002Effect *previous) {
    unsigned int packed;
    unsigned char gravePlayer;
    unsigned short graveIndex;
    unsigned short location;
    int result;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
        return -1;
    }
    packed = Ov002_FindCard(self->eventCopy);
    location = packed;
    gravePlayer = packed;
    graveIndex = packed >> 16;
    if (((location >> 8) & 0xff) == GRAVE) {
        if (Card_IsMonster(gOv002_Duel.records[self->eventCopy].id) != 0) {
            if (Ov002_CanSpecialSummonFromGrave(self->player, gravePlayer, graveIndex) != 0) {
                result = Ov002_StartOptionalActivation(self, previous);
                if (result == 1) {
                    Ov002_StartMarkOncePerTurn(self, previous);
                }
                return result;
            }
        }
    }
    return -1;
}
