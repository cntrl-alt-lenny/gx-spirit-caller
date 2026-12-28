#include "../game/ov002_summon.h"

extern int Ov002_GetSpecialSummonTributeCount(int cardId);
extern int Ov002_MatchesSpecialSummonTribute(int player, int area, int index);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);

int Ov002_HasRequiredSpecialSummonTributes(int summoner, int cardId) {
    int player;
    int slot;
    int hasReusableZone = 0;
    int remaining = Ov002_GetSpecialSummonTributeCount(cardId);
    int offset = 0;
    Ov002Selection *choice = &SUMMON;
    choice->player = summoner;
    choice->card = cardId;
    choice->specialSummon = 1;
    choice->count = 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_MatchesSpecialSummonTribute(player, slot, offset) != 0) {
                if (player == summoner && slot <= LAST_MONSTER_SLOT) {
                    if (Ov002_IsZoneUsable(player, slot) != 0) {
                        hasReusableZone = 1;
                    }
                }
                remaining--;
            }
        }
    }
    if (remaining > 0) {
        return 0;
    }
    if (hasReusableZone == 0) {
        if (Ov002_CountFreeMonsterZones(summoner) == 0) {
            return 0;
        }
    }
    return 1;
}
