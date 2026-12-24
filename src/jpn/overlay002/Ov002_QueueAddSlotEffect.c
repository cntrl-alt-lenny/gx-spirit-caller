/* Ov002_QueueAddSlotEffect: pack a command into the Ov002_QueueCommand event
 * queue (19 band-callers; sibling of Ov002_QueueDeckShuffle). arg1/arg3 low
 * bytes become the packed payload; arg0 selects the 0x8000 "set" bit OR'd
 * with command code 0x36; arg2 passes through; the 5th (u16 stack) arg is
 * forwarded as the 4th queue field.
 */

extern void Ov002_QueueCommand(unsigned short a, unsigned short b,
                               unsigned short c, unsigned short d);

void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4) {
    Ov002_QueueCommand((unsigned short)((arg0 ? 0x8000 : 0) | 0x36),
                               (unsigned short)((arg1 & 0xff) | ((unsigned char)arg3 << 8)),
                               arg2,
                               arg4);
}
