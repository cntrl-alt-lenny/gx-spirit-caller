extern unsigned char data_0219ebc4[];
extern int func_02054d14(void *a, unsigned char *table, int mask, int zero, void *buf, int *cap);
extern int Gs_IsSocketReadable(void *a);
extern void GsReport_HandleQueryPacket(void *self, unsigned char *table, int idx, void *from);

void func_02067560(char *self) {
    unsigned char buf[8];
    int cap = 8;
    int idx;

    if (*(int *)(self + 0xc4) == 0) return;
    if (Gs_IsSocketReadable(*(void **)self) == 0) return;

    do {
        idx = func_02054d14(*(void **)self, data_0219ebc4, 0xff, 0, buf, &cap);
        if (idx != -1) {
            data_0219ebc4[idx] = 0;
            GsReport_HandleQueryPacket(self, data_0219ebc4, idx, buf);
        }
    } while (Gs_IsSocketReadable(*(void **)self) != 0);
}
