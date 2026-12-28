/* The first five targets are stored on the effect and the rest in the ring.
 * Bits 5 through 13 hold the copy number. */
typedef unsigned short u16;

struct Node0223def4 {
    char _pad[8];
    u16 arr8[5];   /* +8 */
    u16 f18;       /* +0x12 */
};

extern u16 gOv002_ExtraTargets[];

int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index) {
    u16 *p;
    if (index < 5) {
        p = &effect->arr8[index];
    } else {
        int n = (effect->f18 + index - 5) % 128;
        p = &gOv002_ExtraTargets[n];
    }
    return (unsigned)((u16)*p << 18) >> 23;
}
