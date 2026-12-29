#include "../game/ov002_duel.h"
#include "../game/ov002_field_counts.h"

int Ov002_CountMonstersByFaceAndPosition(int player, u16 faceUp, u16 battlePosition) {
    int count = 0;
    int i;
    Ov002Player *side = &gOv002_Duel.players[player & 1];

    for (i = 0; i < 5; i++) {
        if (side->slots[i].card.id != 0) {
            if (faceUp == side->slots[i].faceUp && battlePosition == side->slots[i].battlePosition) {
                count++;
            }
        }
    }
    return count;
}
