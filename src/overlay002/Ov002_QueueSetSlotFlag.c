extern int data_ov002_022cf1ac[];
extern void Ov002_WriteSlotFlag(int a, int b, int c, int d);
extern void Ov002_QueueCommand(unsigned short a, unsigned short b, unsigned short c, unsigned short d);

void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3) {
    if (arg3 != ((*(unsigned int *)((char *)data_ov002_022cf1ac + (arg0 & 1) * 0x868 + arg1 * 20) >> arg2) & 1)) {
        Ov002_WriteSlotFlag(arg0, arg1, arg2, arg3);
        Ov002_QueueCommand((unsigned short)((arg0 != 0 ? 0x8000 : 0) | 0x2a), arg1, arg2, arg3);
    }
}
