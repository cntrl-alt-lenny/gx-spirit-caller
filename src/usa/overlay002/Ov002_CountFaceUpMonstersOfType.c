#include "../game/ov002_field_counts.h"

int Ov002_CountFaceUpMonstersOfType(int player, int type) {
    return Ov002_CountFaceUpMonstersOfTypeExcept(player, type, -1);
}
