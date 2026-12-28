#include "../game/ov002_effect.h"


extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
extern char gOv002_Duel_DeckCount[];

int Ov002_CanActivateNinjitsuArtOfTransformation(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) != 0) {
        return (*(int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868)
                + Ov002_CountHandExceptSource(self, self->player)) != 0;
    }
    return 0;
}
