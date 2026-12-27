typedef struct {
    unsigned char pad[0x3c];
    unsigned char field_3c;
} Inner_02087df4;

typedef struct {
    Inner_02087df4 *inner;
} Outer_02087df4;

extern short data_020c3104[];
extern void SND_SetTrackVolume(int tracks, int, int value);

void func_02087d0c(Outer_02087df4 *p, int a1, int a2) {
    Inner_02087df4 *inner = p->inner;
    if (inner == 0) {
        return;
    }
    SND_SetTrackVolume(inner->field_3c, a1, data_020c3104[a2]);
}
