extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsNormalSummonAllowed(int player);

int Ov002_CanSetMonster(int arg0) {
    if ((Ov002_CountActiveCards(0x135D) != 0) &&
        (Ov002_IsNormalSummonAllowed(arg0) == 0)) {
        return 0;
    }
    if (Ov002_SlotHasCurrentTurnEffect(arg0, 0xB, 0x15AD) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffectValue(arg0, 0xB, 0x1679, 1) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(arg0, 0xB, 0x1578) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(arg0, 0xB, 0x1A92) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(arg0, 0xB, 0x1A1B) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(arg0, 0xB, 0x1436) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(arg0, 0x1972, -1) == 0) {
        return 1;
    }
    return 0;
}
