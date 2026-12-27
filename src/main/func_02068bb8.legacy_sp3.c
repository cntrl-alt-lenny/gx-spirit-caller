extern void *data_0219ecc8;
extern int GsHash_CountItems(void *p);
extern void GsHash_FreeTable(void *self);

void func_02068bb8(int unused0) {
    if (data_0219ecc8 == 0) {
        return;
    }
    if (GsHash_CountItems(data_0219ecc8) != 0) {
        return;
    }
    GsHash_FreeTable(data_0219ecc8);
    data_0219ecc8 = 0;
}
