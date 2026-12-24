typedef struct {
    unsigned int pad[8];
    unsigned int bits[2];
    unsigned int tail[3];
} Entry;
extern Entry gOv008_Shop[];
extern unsigned int data_ov008_021b2688[][13];
extern int Ov008_GetBoughtPack(int thr);
extern int Ov008_GetBoughtCopy(int thr);

int Ov008_TakeCopyRarity(int arg) {
    int row = Ov008_GetBoughtPack(arg);
    int nth = Ov008_GetBoughtCopy(arg);
    int i;
    int count = 0;
    unsigned int result;
    unsigned int value;
    for (i = 0; i < 64; i++) {
        if (gOv008_Shop[row].bits[i / 32] & (1 << (i % 32))) {
            if (count == nth) break;
            count++;
        }
    }
    result = data_ov008_021b2688[row][i / 16] >> ((i % 16) * 2);
    data_ov008_021b2688[row][i / 16] &= ~(3 << ((i % 16) * 2));
    result &= 3;
    if (result == 0) result++;
    return result;
}
