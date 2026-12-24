/* SpriteList_SetAffine (main, class D) — wrapper: alloc/get obj via SpriteList_GetAffine,
 * build matrix into a local 4-word buffer via SpriteList_MakeMatrix, then store each
 * matrix word >>4 (asr) as a halfword into obj at strided offsets
 * 0x6,0xe,0x16,0x1e (store-order). Args: r0,r1 unused passthrough? r2,r3 +
 * two stack args (sp+0x18, sp+0x1c). */
extern char *SpriteList_GetAffine(int a, int b);
extern void  SpriteList_MakeMatrix(int a0, int a1, int idxsrc, int *out);

char *SpriteList_SetAffine(int a0, int a1, int p2, int p3, int s18, int *s1c) {
    char *obj = SpriteList_GetAffine(a0, a1);
    SpriteList_MakeMatrix(p2, p3, s18, s1c);
    *(short *)(obj + 0x6)  = (short)(s1c[0] >> 4);
    *(short *)(obj + 0xe)  = (short)(s1c[1] >> 4);
    *(short *)(obj + 0x16) = (short)(s1c[2] >> 4);
    *(short *)(obj + 0x1e) = (short)(s1c[3] >> 4);
    return obj;
}
