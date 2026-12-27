/* ForceStopSeq: cache arg0 in r4. If p->f2c (u8) == 2, call
 * SND_SetPlayerVolume(p->f3c, 0xfffffd2d). Always: SND_StopSeq(p->f3c) then
 * tail ShutdownPlayer(p). The 0xfffffd2d is a pool-loaded constant arg.
 */

struct Func02087790Obj {
    char _pad00[0x2c];
    unsigned char f2c;
    char _pad2d[0xf];
    unsigned char f3c;
};

extern void SND_SetPlayerVolume(int player, int volume);
extern void SND_StopSeq(int player);
extern void ShutdownPlayer(void *player);

void ForceStopSeq(struct Func02087790Obj *p) {
    if (p->f2c == 2) {
        SND_SetPlayerVolume(p->f3c, 0xfffffd2d);
    }
    SND_StopSeq(p->f3c);
    ShutdownPlayer(p);
}
