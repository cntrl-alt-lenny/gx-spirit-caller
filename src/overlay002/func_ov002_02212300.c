/* func_ov002_02212300: guard Ov002_IsTargetStillThere(self,0,0)!=0. Resolve
 * byte1/byte2 from Ov002_GetTargetSlot(self,0)'s low/high byte; if the
 * per-player cf1a4 u16 at byte2*20 is nonzero, forward to
 * Ov002_QueueAddSlotEffect(byte1,byte2,0x1119,4,0). Always returns 0. */
typedef unsigned short u16;

extern char data_ov002_022cf1a4[];
extern int Ov002_IsTargetStillThere(void *self, int flag, int *outPtr);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *self, int idx);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

int func_ov002_02212300(void *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        int result = Ov002_GetTargetSlot(self, 0);
        int byte1 = result & 0xff;
        u16 u16val = (u16)result;
        int byte2 = (u16val >> 8) & 0xff;
        if (*(unsigned short *)(data_ov002_022cf1a4 + (byte1 & 1) * 0x868 + byte2 * 20) != 0) {
            Ov002_QueueAddSlotEffect(byte1, byte2, 0x1119, 4, 0);
        }
    }
    return 0;
}
