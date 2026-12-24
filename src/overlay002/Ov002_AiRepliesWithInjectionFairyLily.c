/* Ov002_AiRepliesWithInjectionFairyLily: gOv002_Battle[0] and [1] must differ. Then
 * BOTH per-player u16 lookups in data_ov002_022cf1a2 (keyed by
 * [0]&1,[7]*20 and [1]&1,[8]*20 respectively) matter: the first must be 0,
 * and the result is whether the second is also 0. */
extern int gOv002_Battle[];
extern unsigned short data_ov002_022cf1a2[];

int Ov002_AiRepliesWithInjectionFairyLily(void) {
    int p0 = gOv002_Battle[0];
    int p1 = gOv002_Battle[1];

    if (p0 == p1)
        return 0;

    {
        unsigned short v1 = *(unsigned short *)((char *)data_ov002_022cf1a2 + (p0 & 1) * 0x868 + gOv002_Battle[7] * 20);
        if (v1 != 0)
            return 0;
    }
    {
        unsigned short v2 = *(unsigned short *)((char *)data_ov002_022cf1a2 + (p1 & 1) * 0x868 + gOv002_Battle[8] * 20);
        return v2 == 0;
    }
}
