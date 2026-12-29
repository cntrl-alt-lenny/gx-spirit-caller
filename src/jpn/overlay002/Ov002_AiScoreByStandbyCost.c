#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_events.h"

int Ov002_AiScoreByStandbyCost(int player, int slotIndex) {
    char *base = (char *)&DUEL + (player & 1) * (int)sizeof(Ov002Player);
    Ov002CardWord *s = (Ov002CardWord *)(base + slotIndex * 20 + 48);

    return Ov002_GetStandbyLifePointCost(s->id);
}
