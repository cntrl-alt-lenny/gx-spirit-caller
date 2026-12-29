#include "../game/ov002_fusion_rules.h"

extern unsigned int Card_GetType(int id);
extern int Card_HasSameName(int first, int second);

int Ov002_CardMatchesFusionRequirement(int requirement, int cardId) {
    if (requirement <= 0x14) {
        return requirement == Card_GetType(cardId);
    }
    return Card_HasSameName(requirement, cardId);
}
