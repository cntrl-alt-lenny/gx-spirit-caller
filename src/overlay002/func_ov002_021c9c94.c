extern int Ov002_SlotHasEffect(int, int, int);
extern int Ov002_SlotHasEffectValue(int, int, int, int);
extern int func_ov002_021b4098(int, int, int);
extern int Ov002_CountActiveCardsOf(int, int, int);
extern int Ov002_CountActiveCards(int);
extern int func_ov002_021c9e14(int);

int func_ov002_021c9c94(int arg0) {
    if ((Ov002_CountActiveCards(0x135D) != 0) &&
        (func_ov002_021c9e14(arg0) == 0)) {
        return 0;
    }
    if (func_ov002_021b4098(arg0, 0xB, 0x15AD) != 0) {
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
