typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 pad0;
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u16 e;
} Data68;

typedef struct {
    u16 pad[0x180];
    u32 flags;
} Data68b;

extern Data68 data_ov002_022cdb88;
extern Data68b data_ov002_022cd888;
extern u32 data_ov002_022cdb8c;
extern void func_ov002_0229cc30(void *p);

void Ov002_ReceiveCommand(u16 a, u16 b, u16 c, u16 d) {
    data_ov002_022cdb88.a = a;
    data_ov002_022cdb88.b = b;
    data_ov002_022cdb88.c = c;
    data_ov002_022cdb88.d = d;
    data_ov002_022cd888.flags |= 4;
    data_ov002_022cdb88.e &= ~0xff;
    func_ov002_0229cc30(&data_ov002_022cdb8c);
}
