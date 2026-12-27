/* Ov002_RevealFaceDownDefender: per-player table lookup guard; if the entry is
 * zero, re-derive the two cd314 fields fresh (may have been mutated by
 * the intervening calls) and fire two more sinks. Always returns 1. */
extern char gOv002_Battle[];
extern char data_ov002_022cf0c4[];
#define CD3F4_I(off) (*(int *)(gOv002_Battle + (off)))

extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern void Ov002_QueueWait(int threshold);

int Ov002_RevealFaceDownDefender(void) {
    int idx = (CD3F4_I(0x4) & 1) * 0x868;
    int stride = CD3F4_I(0x20) * 20;
    if (*(unsigned short *)(data_ov002_022cf0c4 + idx + stride) == 0) {
        Ov002_QueueFlipCardDisplay(CD3F4_I(0x4), CD3F4_I(0x20), 1);
        Ov002_QueueWait(30);
        Ov002_QueueFlipCardDisplay(CD3F4_I(0x4), CD3F4_I(0x20), 0);
    }
    return 1;
}
