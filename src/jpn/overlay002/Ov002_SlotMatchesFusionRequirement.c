extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);

#define LAST_TYPE_REQUIREMENT 20

/* A requirement up to 20 is a monster type, a larger one the ID of a card. */
int Ov002_SlotMatchesFusionRequirement(int requirement, int player, int slot) {
    if (requirement <= LAST_TYPE_REQUIREMENT) {
        return Ov002_GetSlotType(player, slot) == requirement;
    }
    return Ov002_SlotMatchesCardId(player, slot, requirement);
}
