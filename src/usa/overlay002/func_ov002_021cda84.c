typedef struct { unsigned short flags, kind, id, count; unsigned char pad[0x804]; int active; int state; } State;
typedef struct { unsigned short player:1, kind:4, id:9, type:2; } Record;
typedef struct { unsigned char pad[0x494]; volatile int index; } History;
extern State data_ov002_022ce870;
extern char data_ov002_022cf0a0[];
extern char data_ov002_022cf0a8[];
typedef struct { unsigned short id:13, type:2, rest:1; unsigned short extra; } Card;
extern Card data_ov002_022d0170[];
extern History data_ov002_022ce1a8;
extern unsigned short data_ov002_022ce640[];
extern int func_ov002_021b98d4(int player, int id);
extern int func_ov002_021b9950(unsigned int a, unsigned int b);
extern int func_ov002_021b99c8(unsigned int a, unsigned int b);
extern void func_ov002_021c2b74(int player, unsigned short id);
extern void func_ov002_021c2c54(int player, unsigned short id);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int func_ov002_0229c6e8(int arg);
void func_ov002_021cda84(void) {
    int f = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    int t = data_ov002_022ce870.kind;
    int v = data_ov002_022ce870.id;
    int u = data_ov002_022ce870.count;
    Record rec;
    int a;
    switch (data_ov002_022ce870.state) {
    case 0:
        if (t == 14) {
            if (func_ov002_021b98d4(f, v) != *(int *)(data_ov002_022cf0a0 + (f & 1) * 0x868) - 1) {
                func_ov002_021c2b74(f, (unsigned short)v);
                func_ov002_0229acd0(0x16, f, t, v);
            }
        }
        if (t == 15) {
            if (func_ov002_021b9950(f, v) != *(int *)(data_ov002_022cf0a8 + (f & 1) * 0x868) - 1) {
                func_ov002_021c2c54(f, (unsigned short)v);
                func_ov002_0229acd0(0x16, f, t, v);
            }
        }
        data_ov002_022ce870.state++;
        break;
    case 1:
        if (func_ov002_0229c6e8(0x16) != 0) return;
        if (u >= 6) {
            rec.player = (unsigned short)f;
            rec.kind = (unsigned short)t;
            rec.id = (unsigned short)v;
            rec.type = data_ov002_022d0170[rec.id].type;
            data_ov002_022ce640[data_ov002_022ce1a8.index] = *(unsigned short *)&rec;
            data_ov002_022ce1a8.index = (data_ov002_022ce1a8.index + 1) & 0x7f;
        }
        if (t != 11) a = 0;
        else a = func_ov002_021b99c8(f, v);
        func_ov002_0229acd0(0x17, f, (unsigned short)((unsigned char)t | ((unsigned char)a << 8)), t == 13 ? 1 : 0);
        data_ov002_022ce870.state++;
        break;
    case 2:
        if (func_ov002_0229c6e8(0x17) == 0) data_ov002_022ce870.active = 0;
        break;
    }
}


