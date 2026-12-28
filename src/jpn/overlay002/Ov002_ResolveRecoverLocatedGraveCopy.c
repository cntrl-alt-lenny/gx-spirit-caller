#include "../game/ov002_effect_steps.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);

/* How this effect reads Ov002Effect.value. */
typedef struct {
    u32 copy : 9;
    u32 : 23;
} CopyValue;

int Ov002_ResolveRecoverLocatedGraveCopy(Ov002Effect *effect) {
    u32 found = Ov002_FindCard(((CopyValue *)&effect->value)->copy);
    u16 place = found;
    u32 high = found >> 16;
    u32 area = (place >> 8) & 0xff;
    u32 player = found & 0xff;
    u16 index = high;

    if (area == GRAVE) {
        Ov002_ReturnGraveCardToHandOrExtra(effect, player, &DUEL.players[player & 1].grave[index]);
    }
    return 0;
}
