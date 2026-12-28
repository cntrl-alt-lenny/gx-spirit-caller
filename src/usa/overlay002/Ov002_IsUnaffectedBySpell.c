extern int Ov002_GetSpellImmunityMask(int player, int slot);

int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect) {
    return ((opposingEffect + 1) & Ov002_GetSpellImmunityMask(player, slot)) > 0;
}
