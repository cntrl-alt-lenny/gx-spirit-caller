/* func_ov002_02220340: guard Ov002_IsTargetStillThere(self,0,0)!=0; decode
 * Ov002_GetTargetSlot(self,0)'s result into (flag=byte0, field=byte1);
 * guard func_ov002_0225764c(self,flag,field)!=0; if self->f0==0x1485,
 * also fire Ov002_QueueSetSlotFlag(flag,field,0x15,1); finally always
 * fire Ov002_TryChangePosition(self,flag,field,0,0) and return 0. */
typedef unsigned short u16;

struct Self { u16 f0; u16 b0 : 1; };

extern int Ov002_IsTargetStillThere(void *self, int a, int b);
extern unsigned short Ov002_GetTargetSlot(void *self, int idx);
extern int func_ov002_0225764c(void *self, int a, int b);
extern void Ov002_QueueSetSlotFlag(int b0, int idx, int a, int b);
extern int Ov002_TryChangePosition(void *self, int player, int idx, int arg3, int arg4);

int func_ov002_02220340(struct Self *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) == 0)
        goto ret0;
    {
        int result = Ov002_GetTargetSlot(self, 0);
        int flag = result & 0xff;
        int field = ((int)(u16)result >> 8) & 0xff;
        if (func_ov002_0225764c(self, flag, field) == 0)
            goto ret0;
        if (self->f0 == 0x1485)
            Ov002_QueueSetSlotFlag(flag, field, 0x15, 1);
        Ov002_TryChangePosition(self, flag, field, 0, 0);
    }
ret0:
    return 0;
}
