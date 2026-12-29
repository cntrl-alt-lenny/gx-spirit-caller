#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveReviveEventCopyInFaceUpDefence(Ov002Effect *effect, Ov002Effect *previous) {
    u32 location;
    int player, index;
    u16 upper, low;
    u8 area;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    location = Ov002_FindCard(effect->eventCopy);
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
