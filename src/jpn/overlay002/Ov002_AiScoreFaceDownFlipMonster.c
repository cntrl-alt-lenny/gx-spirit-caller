#include "../game/ov002_ai.h"
#include "../game/ov002_field.h"
#include "../game/ov002_ai_targets.h"

extern int Card_GetFlipKind(int id);

/* Slot score for the computer player's target choice: 1 for a face-down monster with
 * either flip kind, else 0. */
int Ov002_AiScoreFaceDownFlipMonster(int player, int slotIndex) {
    int score = 0;

    if (Card_GetFlipKind(SLOT(player, slotIndex).card.id) != 0) {
        if (SLOT(player, slotIndex).faceUp == 0) {
            score = 1;
        }
    }
    return score;
}
