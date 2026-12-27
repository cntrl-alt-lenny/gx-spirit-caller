typedef struct {
    int cur, end, base, unk_0x0c;
    short slot_index, unk_0x12;
    int unk_0x14;
} DuelHeapSlot;

extern DuelHeapSlot data_02102040;
extern void *data_0210202c[5];

void NNSi_GfdSetTexNrmSearchArray(int a, int b, int c, int d, int e) {
    data_0210202c[0] = &data_02102040 + a;
    data_0210202c[1] = &data_02102040 + b;
    data_0210202c[2] = &data_02102040 + c;
    data_0210202c[3] = &data_02102040 + d;
    data_0210202c[4] = &data_02102040 + e;
}
