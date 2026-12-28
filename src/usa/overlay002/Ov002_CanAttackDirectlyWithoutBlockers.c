/* Ov002_CanAttackDirectlyWithoutBlockers: true iff Ov002_PassesDirectAttackRestrictions(player, slot) holds and the
 * opposite player's Ov002_HasDirectAttackBlocker is clear. */
extern int Ov002_PassesDirectAttackRestrictions(int player, int slot);
extern int Ov002_HasDirectAttackBlocker(int player);
int Ov002_CanAttackDirectlyWithoutBlockers(int player, int slot) {
    if (Ov002_PassesDirectAttackRestrictions(player, slot) == 0)
        return 0;
    return Ov002_HasDirectAttackBlocker(1 - player) == 0;
}
