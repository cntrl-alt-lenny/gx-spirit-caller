typedef struct {
    unsigned short pad[2];
    unsigned short value : 8;
    unsigned short upper : 8;
} State;
extern State gOv008_PackList;
extern unsigned short data_ov008_021b2b60[];
extern void Ov008_LoadPackPictures(void);
extern void Ov008_LoadScrolledPacks(int count, int direction);
void Ov008_ScrollPackList(int x) {
    int old = gOv008_PackList.value;
    int value = data_ov008_021b2b60[45] - 6;
    int now;
    int diff;
    int offset = x - 52;
    if (x < 52) value = 0;
    else if (x <= 202) value = offset * value / 150;
    gOv008_PackList.value = (unsigned short)value;
    now = gOv008_PackList.value;
    if (now == old) return;
    diff = now - old;
    if ((diff >= 0 ? diff : -diff) >= 8) {
        Ov008_LoadPackPictures();
        return;
    }
    if (old < now) Ov008_LoadScrolledPacks(diff, 1);
    else Ov008_LoadScrolledPacks(old - now, 0);
}

