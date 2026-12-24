/* Ov002_QueueSetLifePoints: post a 0x26 event (high bit set when arg0) via
 * Ov002_QueueCommand, clamping arg1 to 0xFFFF. */
typedef unsigned short u16;

extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);

void Ov002_QueueSetLifePoints(int arg0, int arg1) {
    int v;
    if (arg1 > 0xFFFF)
        arg1 = 0xFFFF;
    v = (arg0 != 0) ? 0x8000 : 0;
    Ov002_QueueCommand((u16)(v | 0x26), (u16)arg1, 0, 0);
}
