/* Ov002_ResolveColdWave: clone of Ov002_ResolveReverseTrap with constant 0x11.
 */

extern void Ov002_AddPlayerEffect(int player, int b, int c, int d);

int Ov002_ResolveColdWave(unsigned short *p) {
    Ov002_AddPlayerEffect(0, *p, 0x11, 0);
    return 0;
}
