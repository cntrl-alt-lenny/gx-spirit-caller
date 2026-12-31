#include "../game/ov002_card_copies.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"

extern int Card_GetAttack(int id);

int Ov002_AiRepliesWithOptionHunter(Ov002Effect *effect) {
    if (effect->event == EVENT_DESTROYED) {
        return Card_GetAttack(gOv002_DuelCardRecords[effect->departure.copy].id) >= 1500 ? 1 : 0;
    }
    return 0;
}
