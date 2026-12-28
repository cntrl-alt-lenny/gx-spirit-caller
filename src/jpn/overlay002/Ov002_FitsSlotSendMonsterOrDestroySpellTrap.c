/* Bit 15 at offset 2 selects the spell or trap to destroy instead of the monster to send. */

struct Ov002Effect;
extern int Ov002_FitsSlotDestroyOtherSpellTrap(void *effect, int player, int slot);
extern int Ov002_FitsSlotSendSpecifiedOwnMonster(void *effect, int player, int slot);

int Ov002_FitsSlotSendMonsterOrDestroySpellTrap(unsigned short *self, int a, int b) {
    if (((unsigned int)self[1] << 16) >> 31) return Ov002_FitsSlotDestroyOtherSpellTrap(self, a, b);
    return Ov002_FitsSlotSendSpecifiedOwnMonster(self, a, b);
}
