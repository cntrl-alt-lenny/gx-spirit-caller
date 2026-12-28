typedef struct {
    unsigned short pad[2];
    unsigned short value : 8;
    unsigned short upper : 8;
} State;
extern State gOv008_PackList;
extern unsigned short data_ov008_021b2b60[];
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int a0, int r1, int r2, int r3);
void Ov008_ChooseTouchedColumn(int x) {
    int count = data_ov008_021b2b60[45];
    int step;
    int old;
    int i;
    int pos;
    if ((unsigned int)count > 6) count = 6;
    step = 240 / (count * 2);
    old = gOv008_PackList.upper;
    pos = step;
    for (i = 0; i < count; i++) {
        if (x < pos + 24) break;
        pos += step * 2;
    }
    if (i == count) gOv008_PackList.upper = (unsigned short)(count - 1);
    else gOv008_PackList.upper = (unsigned short)i;
    if (old != gOv008_PackList.upper) Sound_PlayEffect(56, -1, 0, 1);
}

