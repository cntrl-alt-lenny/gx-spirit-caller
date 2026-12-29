#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

extern int Card_IsArchfiend(int id);

int Ov002_AiUsesFallingDown(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsArchfiend) == 0) {
        return 0;
    }
    return Ov002_AiUsesControlEquip(effect, previous);
}
