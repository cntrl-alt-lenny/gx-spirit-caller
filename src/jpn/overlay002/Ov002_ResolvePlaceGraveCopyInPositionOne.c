#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *effect, int);
extern int Ov002_FindCard(u32 copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolvePlaceGraveCopyInPositionOne(Ov002Effect *effect, int previous) {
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
        if (func_ov002_021c3304(effect->player, player, index) != 0) {
            func_ov002_0227ab74(effect->player, &DUEL.players[player & 1].grave[index], 1, 1, 0);
        }
    }
    return 0;
}
