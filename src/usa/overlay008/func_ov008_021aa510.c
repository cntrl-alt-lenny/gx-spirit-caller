extern int Pack_ListCards(int val, int *out, int max);
extern int Card_WasObtained(int a);
typedef struct {
    char pad0[0x10];
    unsigned short id;
    char pad12[2];
    int percent;
    char pad18[0x1c];
} Entry;
typedef struct {
    char pad[0x5a];
    unsigned short count;
} State;
extern Entry gOv008_Shop[];
extern State data_ov008_021b2b60;
void Ov008_CountCollected(void) {
    int list[60];
    int i, j, n;
    Entry *p;
    i = 0;
    if (i >= data_ov008_021b2b60.count) return;
    p = gOv008_Shop;
    do {
        n = 0;
        Pack_ListCards(p->id, list, 60);
        j = 0;
        while (list[j] != 0) {
            if (Card_WasObtained(list[j]) != 0) n++;
            j++;
        }
        p->percent = j == 0 ? 0 : n * 100 / j;
        i++;
        p++;
    } while (i < data_ov008_021b2b60.count);
}






