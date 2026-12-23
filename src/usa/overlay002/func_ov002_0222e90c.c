typedef unsigned int u32;
typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int side; };
struct Player { char pad[0xcec]; int side; };
struct Entry { u32 id:13; u32 rest:19; };
struct Table { char pad[0x10]; u32 count; char gap[0x24c]; struct Entry first[110]; struct Entry second[80]; char tail[0x310]; };
extern struct State data_ov002_022ce1a8;
extern struct Player data_ov002_022d008c;
extern struct Table data_ov002_022cf08c[];
struct Count { u32 value; char pad[0x864]; };
extern struct Count data_ov002_022cf09c[];
extern struct Count data_ov002_022cf0a0[];
extern int func_0202e1e0(int x);
extern void func_ov002_021d8038(int arg0, void *arg1, int arg2);
extern void func_ov002_021e1830(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_02257a60(void *p, void *q);
extern void func_ov002_0226af64(int arg0);
static inline int otherSide(int side, const struct Self *self) {
    return side != self->side;
}

int func_ov002_0222e90c(void *p, void *q) {
    const int side = data_ov002_022ce1a8.side;
    int i;
    int id;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (!func_ov002_02257a60(p, q)) return 0;
        data_ov002_022ce1a8.side = data_ov002_022d008c.side;
        func_ov002_021e2a4c((int)&data_ov002_022ce1a8);
        return 0x7f;
    case 0x7f: {
        i = 0;
        if (i < data_ov002_022cf09c[side & 1].value) {
            do {
                id = data_ov002_022cf08c[side & 1].first[i].id;
                if (func_0202e1e0(id) != 0) {
                    func_ov002_021e1830(side, id, 0, otherSide(side, p));
                    return 0x7f;
                }
            } while (++i < data_ov002_022cf08c[side & 1].count);
        }
        return 0x7e;
    }
    case 0x7e: {
        for (i = data_ov002_022cf0a0[side & 1].value - 1; i >= 0; i--) {
            if (func_0202e1e0(data_ov002_022cf08c[side & 1].second[i].id)) {
                func_ov002_021d8038(side, &data_ov002_022cf08c[side & 1].second[i], otherSide(side, p));
                return 0x7e;
            }
        }
        return 0x78;
    }
    case 0x78:
        data_ov002_022ce1a8.side = 1 - side;
        if (data_ov002_022ce1a8.side != data_ov002_022d008c.side) return 0x7f;
        func_ov002_021e2b6c(data_ov002_022d008c.side);
        return 0x64;
    case 0x64:
        func_ov002_0226af64(1 - data_ov002_022d008c.side);
        return 0x63;
    case 0x63:
        func_ov002_0226af64(data_ov002_022d008c.side);
        return 0x62;
    case 0x62:
        func_ov002_021e277c(data_ov002_022d008c.side);
        return 0x61;
    case 0x61:
        func_ov002_021e277c(1 - data_ov002_022d008c.side);
        return 0;
    default:
        return 0;
    }
}
