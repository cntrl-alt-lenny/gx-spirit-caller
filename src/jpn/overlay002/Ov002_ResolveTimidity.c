/* Ov002_ResolveTimidity: clone of Ov002_ResolveColdWave.
 */

extern void Ov002_AddPlayerEffect(int player, int b, int c, int d);

int Ov002_ResolveTimidity(unsigned short *p) {
    Ov002_AddPlayerEffect(0, *p, 0x11, 0);
    return 0;
}
