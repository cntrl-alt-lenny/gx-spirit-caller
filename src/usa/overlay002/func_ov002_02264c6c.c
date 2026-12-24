/* func_ov002_02264c6c: if Ov002_SlotHasEffect(player, 11, 0x151E) is clear accept; else
 * run the Ov002_QueueShowCardEffect / Ov002_AddPlayerEffect follow-ups and reject. */
extern int Ov002_SlotHasEffect(int player, int kind, int code);
extern void Ov002_QueueShowCardEffect(int player, int code);
extern void Ov002_AddPlayerEffect(int player, int code, int c, int d);

int func_ov002_02264c6c(int player) {
    if (Ov002_SlotHasEffect(player, 0xB, 0x151E) == 0)
        return 1;
    Ov002_QueueShowCardEffect(player, 0x151E);
    Ov002_AddPlayerEffect(player, 0x151E, 5, 0);
    return 0;
}
