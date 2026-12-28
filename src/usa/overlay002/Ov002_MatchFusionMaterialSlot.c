#include "../game/ov002_duel.h"
#include "game/card_ids.h"

/* The members of gOv002_Chain that hold the fusion being worked out. */
typedef struct {
    char pad0[0x69c];
    int fusionCardId;
    int unk6a0;
    int materialCount;
    int ambiguousMatches;
    int unk6ac;
    int substituteUsed;
    int materialCodes[5];
} FusionState;
extern FusionState gOv002_Chain;
extern int gOv002_FusionMaterials[];

extern int Ov002_SlotMatchesFusionRequirement(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsFusionSubstitute(int card);

/* Says whether the card in a slot can be one of the materials. A fusion substitute can stand
 * for one material code above 20, once. With `use`, a single match is taken off the list and
 * several matches are counted; for Chimeratech Overdragon `use` 2 tests the card
 * against two codes. */
int Ov002_MatchFusionMaterialSlot(int player, int slot, int use) {
    int i;
    int last = -1;
    int count = 0;
    int substitutes = 0;
    int fusionCardId = gOv002_Chain.fusionCardId;
    int materialCount = gOv002_Chain.materialCount;
    int code;
    Ov002Slot *card;

    if (fusionCardId == CHIMERATECH_OVERDRAGON && use == 2) {
        materialCount = 2;
        gOv002_Chain.materialCodes[1] = 7;
    }
    for (i = 0; i < materialCount; i++) {
        code = gOv002_Chain.materialCodes[i];
        if (Ov002_SlotMatchesFusionRequirement(code, player, slot)) {
            last = i;
            count++;
        } else if (code > 0x14 && gOv002_Chain.substituteUsed == 0) {
            if (Card_IsFusionSubstitute(Ov002_GetSlotCardId(player, slot))) {
                card = &gOv002_Duel.players[player & 1].slots[slot];
                if (((card->flags >> 6) & 1) == 0) {
                    last = i;
                    count++;
                    substitutes++;
                }
            }
        }
    }
    if (count != 0) {
        if (use != 0) {
            if (count > 1) {
                gOv002_Chain.ambiguousMatches++;
                if (count == substitutes) {
                    gOv002_Chain.substituteUsed = 1;
                }
            } else {
                gOv002_FusionMaterials[last] = 0;
                if (substitutes != 0) {
                    gOv002_Chain.substituteUsed = 1;
                }
            }
        }
        return 1;
    }
    return 0;
}
