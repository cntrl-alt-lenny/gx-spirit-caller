typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 flag : 1;
} Obj;

typedef struct {
    char pad[0x5a8];
    int state;
} Data;

extern Data data_ov002_022ce1a8;
extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);
extern void Ov002_QueueDeckShuffle(int a);

int Ov002_ResolvePenguinKnight(Obj *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        return 0x7f;
    case 0x7f:
        Ov002_QueueCommand((self->flag ? 0x8000 : 0) | 0x5a, 1, 0, 0);
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(self->flag);
        return 0;
    }
    return 0;
}
