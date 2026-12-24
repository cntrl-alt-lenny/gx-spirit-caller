typedef unsigned short u16;

struct S02229a40 {
    u16 f0;        /* +0 */
    u16 b0 : 1;    /* +2 bit0 */
    u16 _r2 : 15;
    u16 _lo6 : 6;  /* +4 bits[5:0] */
    u16 f4mid : 9; /* +4 bits[14:6] */
    u16 _hi1 : 1;
};

extern int Ov002_QueueMoveCopyGraveToDeck(int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int a);

int func_ov002_02229950(struct S02229a40 *self) {
    if (Ov002_QueueMoveCopyGraveToDeck(self->b0, self->f4mid, 1))
        Ov002_QueueDeckShuffle(self->b0);
    return 0;
}
