/* Ov015_InitScroller: construct the scroller — open the stream, bind it to the
 * window with the supplied bounds, set the 0x1000 mode, then seed the default
 * window geometry (0..0x100 x 0..0xc0, step 0x10) and the derived +0x64 row
 * count. (ov015) */
extern int  NNS_G2dGetAnimSequenceByIdx(int, int);
extern void NNS_G2dInitCellAnimation(void *, int, int);
extern void NNS_G2dSetCellAnimationSpeed(void *, int);
void Ov015_InitScroller(void *o, int src, int arg) {
    NNS_G2dInitCellAnimation(o, NNS_G2dGetAnimSequenceByIdx(src, 0), arg);
    NNS_G2dSetCellAnimationSpeed(o, 0x1000);
    *(int *)((char *)o + 0x8) = 1;
    *(int *)((char *)o + 0x5c) = 0;
    *(short *)((char *)o + 0x6c) = 0x10;
    *(int *)((char *)o + 0x68) = 1;
    *(short *)((char *)o + 0x54) = 0;
    *(short *)((char *)o + 0x56) = 0;
    *(short *)((char *)o + 0x58) = 0x100;
    *(short *)((char *)o + 0x5a) = 0xc0;
    *(int *)((char *)o + 0x60) = 0;
    *(int *)((char *)o + 0x64) =
        0xc0 / *(short *)((char *)o + 0x6c) - 1;
}
