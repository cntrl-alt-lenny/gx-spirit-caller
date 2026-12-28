extern int Ov002_GetTrapImmunityMask(int player, int slot);

int Ov002_IsUnaffectedByTrap(int player, int slot, int opposingEffect) {
    return ((opposingEffect + 1) & Ov002_GetTrapImmunityMask(player, slot)) > 0;
}
