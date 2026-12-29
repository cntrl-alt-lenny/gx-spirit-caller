#include "../game/ov002_field_counts.h"

int Ov002_CountFaceUpMonstersOfAttribute(int player, int attribute) {
    return Ov002_CountFaceUpMonstersOfAttributeExcept(player, attribute, -1);
}
