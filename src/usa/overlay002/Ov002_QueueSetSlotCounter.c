/* Ov002_QueueSetSlotCounter: Ov002_QueueCommand arg-pack tail-call, kind 0x3a, flag->0x8000
 * bit. Needs (unsigned)arg2 >> 16 to get lsr not asr for the hi half. */
extern void Ov002_QueueCommand(unsigned short packed, unsigned short a,
                               unsigned short b, unsigned short c);

void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2) {
    unsigned char a1 = (unsigned char)arg1;
    unsigned short packed = (unsigned short)((flag ? 0x8000 : 0) | 0x3a);
    Ov002_QueueCommand(packed, a1, (unsigned short)arg2,
                                (unsigned short)((unsigned)arg2 >> 16));
}
