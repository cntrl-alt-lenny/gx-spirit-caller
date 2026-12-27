/* Both the monster to send and a different spell or trap to destroy must be available. */
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_FitsSlotSendSpecifiedOwnMonster(void *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyOtherSpellTrap(void *effect, int player, int slot);

int Ov002_CanActivateSendMonsterAndHitSpellTrap(void *self) {
    if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotSendSpecifiedOwnMonster) == 0)
        return 0;
    return Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyOtherSpellTrap) != 0;
}
