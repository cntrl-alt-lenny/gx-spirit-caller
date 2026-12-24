/* Ov002_QueueFlipCardDisplay: if player (arg0&1)'s row arg1 slot id is set, pack
 * (0x8000?|0x35, arg1, arg2, 8) into the Ov002_QueueCommand event queue. */
struct slot { unsigned int id : 13; };
extern char data_ov002_022cf16c[];
extern void Ov002_QueueCommand(unsigned short a, unsigned short b,
                               unsigned short c, unsigned short d);
void Ov002_QueueFlipCardDisplay(int arg0, int arg1, int arg2) {
    char *base = data_ov002_022cf16c + (arg0 & 1) * 0x868;
    if (((struct slot *)(base + arg1 * 20 + 48))->id == 0)
        return;
    Ov002_QueueCommand((unsigned short)((arg0 ? 0x8000 : 0) | 0x35),
                        (unsigned short)arg1, (unsigned short)arg2, 8);
}
