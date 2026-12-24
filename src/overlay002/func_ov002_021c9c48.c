/* func_ov002_021c9c48: true iff Ov002_SlotHasEffectValue(...,0x1679) is clear and
 * Ov002_SlotHasEffect(...,0x1a1b) is also clear. */
extern int Ov002_SlotHasEffectValue(int a, int b, int c, int d);
extern int Ov002_SlotHasEffect(int a, int b, int c);
int func_ov002_021c9c48(int arg0) {
    if (Ov002_SlotHasEffectValue(arg0, 11, 0x1679, 2) != 0)
        return 0;
    return Ov002_SlotHasEffect(arg0, 11, 0x1a1b) == 0;
}
