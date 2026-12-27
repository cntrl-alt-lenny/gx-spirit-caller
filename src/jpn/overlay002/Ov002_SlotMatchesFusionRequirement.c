/* Ov002_SlotMatchesFusionRequirement: for arg0 <= 20, 1 iff Ov002_GetSlotType(arg1, arg2) equals
 * arg0; else hand (arg1, arg2, arg0) to Ov002_SlotMatchesCardId. */
#include "ov002_core.h"
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
int Ov002_SlotMatchesFusionRequirement(int arg0, int arg1, int arg2) {
    if (arg0 <= 20) return Ov002_GetSlotType(arg1, arg2) == arg0;
    return Ov002_SlotMatchesCardId(arg1, arg2, arg0);
}
