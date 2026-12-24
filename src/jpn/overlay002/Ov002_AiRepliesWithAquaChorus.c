typedef unsigned short u16;
typedef unsigned int   u32;
struct Self { u16 f0; u16 b0 : 1; u16 rest : 15; };
struct Ov002Slot { u32 id : 13; };

extern char data_ov002_022cf08c[];
extern int  Ov002_CountOtherFaceUpMonstersWithSameId(int b0, int i);

int Ov002_AiRepliesWithAquaChorus(struct Self *self) {
    int i;
    for (i = 0; i < 5; i++) {
        char *row = data_ov002_022cf08c + (self->b0 & 1) * 0x868 + i * 0x14;
        if (((struct Ov002Slot *)(row + 0x30))->id != 0 &&
            *(u16 *)(row + 0x38) != 0) {
            if (Ov002_CountOtherFaceUpMonstersWithSameId(self->b0, i) > 0) return 1;
        }
    }
    return 0;
}
