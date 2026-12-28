#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolvePlaceGraveCopyInPositionOne(Ov002Effect *effect, Ov002Effect *previous) {
    u32 location;
    int player, index;
    u16 upper, low;
    u8 area;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    location = Ov002_FindCard(((Ov002AiEventDetail *)&effect->value)->copy);
    low = location;
    upper = location >> 16;
    area = low >> 8;
    player = (u8)location;
    index = upper;
    if (area == GRAVE) {
        if (Ov002_CanSpecialSummonFromGrave(effect->player, player, index) != 0) {
            Ov002_StartSpecialSummon(effect->player, &DUEL.players[player & 1].grave[index], 1, 1, 0);
        }
    }
    return 0;
}
