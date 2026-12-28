/* Pass the packed slot to Ov002_QueueRemoveSlotEffectByPair for both players and all 11 slots. */

extern void Ov002_QueueRemoveSlotEffectByPair(int player, int slot, int source, int all);

void Ov002_RemoveLinksToSlot(int lo, int hi)
{
    int i, j;
    unsigned short packed = (unsigned short)(((unsigned char)lo) |
                                              (((unsigned char)hi) << 8));
    for (i = 0; i < 2; i++)
        for (j = 0; j <= 10; j++)
            Ov002_QueueRemoveSlotEffectByPair(i, j, packed, 1);
}
