/* func_ov002_02264bfc: 3-guard chain (each returning 1 early), then a
 * 2-call finisher returning 0. */
extern int Ov002_SlotHasEffect(int arg0, int a, int b);
extern int Ov002_CountMonsters(int arg0);
extern void Ov002_QueueShowCardEffect(int arg0, int b);
extern void Ov002_AddPlayerEffect(int arg0, int b, int c, int d);

int func_ov002_02264bfc(int arg0) {
    if (Ov002_SlotHasEffect(arg0, 11, 0x151e) == 0)
        goto return_one;
    if (Ov002_CountMonsters(arg0) == 0)
        goto return_one;
    if (Ov002_CountMonsters(1 - arg0) != 0)
        goto return_one;
    Ov002_QueueShowCardEffect(arg0, 0x151e);
    Ov002_AddPlayerEffect(arg0, 0x151e, 5, 0);
    return 0;
return_one:
    return 1;
}
