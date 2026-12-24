extern int Ov002_IsTargetStillThere(void *self, int flag, int *out);
extern int func_ov002_0225764c(void *self, int a, int b);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

typedef struct {
    unsigned short bit0 : 1;
} Field2T;

int func_ov002_0222f2b0(void *self) {
    int local;

    if (Ov002_IsTargetStillThere(self, 0, &local) == 0) {
        goto fail;
    }

    {
        int byte0 = local & 0xff;
        unsigned short lo16 = (unsigned short)local;
        int byte1 = ((int)lo16 >> 8) & 0xff;

        if (func_ov002_0225764c(self, byte0, byte1) == 0) {
            goto fail;
        }

        {
            unsigned short field0 = *(unsigned short *)((char *)self + 0);
            int flag = 0;

            if (field0 == 0x1a0b) {
                flag = ((Field2T *)((char *)self + 2))->bit0;
            }

            Ov002_QueueAddSlotEffect(byte0, byte1, field0, 1, (unsigned short)flag);
        }
    }

fail:
    return 0;
}
