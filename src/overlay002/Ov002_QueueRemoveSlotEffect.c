/* Ov002_QueueRemoveSlotEffect: when Ov002_SlotHasEffect(arg0, arg1, arg2) holds, post a 0x37
 * event via Ov002_QueueCommand (high bit from arg0, arg1 byte | 0x100, arg2, arg3). */
typedef unsigned short u16;

extern int Ov002_SlotHasEffect(int a, int b, int c);
extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);

void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3) {
    int v;
    if (Ov002_SlotHasEffect(arg0, arg1, arg2) == 0)
        return;
    v = (arg0 != 0) ? 0x8000 : 0;
    Ov002_QueueCommand((u16)(v | 0x37), (u16)((arg1 & 0xFF) | 0x100), (u16)arg2, (u16)arg3);
}
