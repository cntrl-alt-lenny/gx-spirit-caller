typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 data[0x80];
} GameInfo;

typedef struct {
    u32 words[32];
} GameInfoWords;

typedef struct {
    u16 type;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u8 mac[6];
    u16 f10;
    u16 f12;
    u16 f14;
    u8 ssid[0x20];
    u16 f36;
    GameInfoWords info;
} ScanEvent;

typedef struct {
    u16 type;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
} StartEvent;

typedef struct {
    u16 type;
    u16 f2;
    u16 f4;
    u16 f6;
    int f8;
    int fc;
    u16 f10;
    u16 f12;
    u8 mac[6];
    u16 f1a;
    int f1c;
    u16 f20;
    u16 f22;
    char pad[0x20];
} Event;

typedef void (*EventCb)(Event *ev);

typedef struct {
    int f0;
    u16 f4;
    u16 f6;
    u8 b[6];
} Msg;

typedef struct {
    u8 desc[0xc0];
    ScanEvent ev;
    u8 pad178[8];
} Record;

typedef struct {
    u8 pad0[0x40];
    u8 params[0x400];
    u8 scanBuf[0xc0];
    u16 f500;
    u16 f502;
    void *f504;
    void *f508;
    u8 f50c;
    u8 f50d;
    u8 pad50e[0xa];
    u16 f518;
    u16 f51a;
    void (*fn)(int event, void *arg);
    u16 *f520;
    u16 f524;
    u16 f526;
    u16 f528;
    u16 f52a;
    u16 f52c;
    u8 pad52e[0xb2];
    u16 f5e0;
    u16 f5e2;
    int f5e4;
    int f5e8;
    int f5ec;
    u8 pad5f0[0x10];
    Record records[16];
} Work;

typedef struct {
    u8 pad0[0x1316];
    u16 f1316;
} Shared;

extern Work *data_021a98f8;
extern Shared *data_021a98fc;
extern u16 data_021a98f0, data_021026ec, data_021026f0, data_021026f4, data_021026f8;
extern Msg data_021a9900;

extern void func_020928cc(void *ptr, int size);
extern void func_02093bfc(void);
extern void func_02093fb8(u32 dmaNo, u32 src, u32 dest, u32 size);
extern void func_020944a4(int src, int dst, int size);
extern int func_0209e7f0(int id, EventCb cb, int arg);
extern int func_0209ea24(int a, u16 *buf, void *src, u32 w, u16 extra);
extern int func_0209ecc8(int a0, Msg *msg);
extern int func_0209efe8(int a0);
extern int func_0209f470(void *a0, void *a1, int a2, int a3, u16 a4, u16 a5, u16 a6, int a7, int a8, int a9, int a10);
extern int func_020a06b0(int a, int b, int c, int d, u16 e);
/* Declared with int parameters, as the matched callers do: the original passes the result unnarrowed. */
extern void func_020a35dc(int a, int b);
extern int func_020a3a2c(void);
extern int func_020a5458(void);
extern int func_020a54c0(Msg *p);
extern void func_020a4a94(Event *ev);

static inline void storeScan(Work *s, ScanEvent *ev) {
    Record *records = s->records;
    int i;

    for (i = 0; i < s->f5e0; i++) {
        if (ev->mac[0] == records[i].ev.mac[0]
            && ev->mac[1] == records[i].ev.mac[1]
            && ev->mac[2] == records[i].ev.mac[2]
            && ev->mac[3] == records[i].ev.mac[3]
            && ev->mac[4] == records[i].ev.mac[4]
            && ev->mac[5] == records[i].ev.mac[5]) {
            records[i].ev.f36 = ev->f36;
            records[i].ev.info = ev->info;
            func_020928cc(&s->records[i], 0xc0);
            func_02093fb8(data_021a98f0, (u32)s->scanBuf, (u32)&s->records[i], 0xc0);
            s->f5ec = i;
            return;
        }
    }
    if (i < 16) {
        s->f5e0 = i + 1;
        func_020944a4((int)ev, (int)&records[i].ev, 0xb8);
        func_020928cc(&s->records[i], 0xc0);
        func_02093fb8(data_021a98f0, (u32)s->scanBuf, (u32)&s->records[i], 0xc0);
        s->f5ec = i;
    }
}

void func_020a41f8(u16 *e) {
    Work *s = data_021a98f8;

    switch (e[0]) {
    case 0:
        if (e[1] != 0) {
            s->fn(0x100, e);
            return;
        }
        s->fn(0x15, e);
        func_020a35dc(0x1d, func_020a06b0((int)func_020a41f8, data_021026f8, data_021026f0, data_021026ec, data_021026f4));
        break;
    case 0x1d:
        if (e[1] != 0) {
            s->fn(0x100, e);
            return;
        }
        data_021a9900.f0 = (int)s->scanBuf;
        if (data_021a9900.f4 == 0) data_021a9900.f4 = 1;
        if (data_021a9900.f6 == 0) data_021a9900.f6 = 0xc8;
        data_021a9900.b[0] = 0xff;
        data_021a9900.b[1] = 0xff;
        data_021a9900.b[2] = 0xff;
        data_021a9900.b[3] = 0xff;
        data_021a9900.b[4] = 0xff;
        data_021a9900.b[5] = 0xff;
        s->f5e4 = 1;
        s->f5e8 = 1;
        func_020a35dc(10, func_0209ecc8((int)func_020a41f8, &data_021a9900));
        break;
    case 10: {
        ScanEvent *ev = (ScanEvent *)e;
        if (ev->f2 != 0) {
            s->fn(0x100, e);
            return;
        }
        switch (ev->f8) {
        case 3:
            break;
        case 5:
            storeScan(s, ev);
            s->fn(4, e);
            if (s->f5e4 == 0) return;
            if (s->f5e8 != 0 && func_020a54c0(&data_021a9900) == 0) func_020a3a2c();
            func_020a35dc(10, func_0209ecc8((int)func_020a41f8, &data_021a9900));
            break;
        case 4:
            s->fn(5, e);
            if (s->f5e4 == 0) return;
            if (s->f5e8 != 0 && func_020a54c0(&data_021a9900) == 0) func_020a3a2c();
            func_020a35dc(10, func_0209ecc8((int)func_020a41f8, &data_021a9900));
            break;
        default:
            s->fn(0x100, e);
            break;
        }
        break;
    }
    case 11:
        if (e[1] != 0) {
            s->fn(0x100, e);
            return;
        }
        func_020a35dc(12, func_0209ea24((int)func_020a41f8, s->f520, 0, 1, 0));
        break;
    case 12: {
        StartEvent *ev = (StartEvent *)e;
        if (ev->f2 != 0) {
            s->f5e0 = 0;
            s->fn(11, e);
            return;
        }
        switch (ev->f8) {
        case 6:
            s->f52a = 0;
            s->f528 = 1;
            break;
        case 7:
            s->f5e2 = ev->fa;
            s->fn(6, e);
            s->f52a = 1;
            if (func_0209e7f0(1, func_020a4a94, 0) != 0) break;
            func_020a35dc(14, func_0209f470((void *)func_020a41f8, s->f504, s->f51a, (int)s->params,
                s->f518, (u16)(s->f52c == 0), 0, 0, 0, 1, 1));
            break;
        case 9:
            s->fn(10, e);
            s->f52a = 0;
            s->f528 = 0;
            break;
        case 26:
            break;
        default:
            s->fn(0x100, e);
            break;
        }
        break;
    }
    case 14:
        switch (e[2]) {
        case 10:
            s->f528 = 1;
            if (func_020a5458() == 0) return;
            s->fn(25, 0);
            break;
        case 12:
            break;
        case 13:
            break;
        default:
            s->fn(0x100, e);
            break;
        }
        break;
    case 15:
        s->f50c = 0;
        if (e[1] == 0) {
            s->fn(8, e);
        } else if (e[1] == 9) {
            s->fn(0x29, e);
        } else {
            s->fn(0x12, e);
        }
        s->fn(25, 0);
        break;
    case 1:
        if (e[1] != 0) {
            s->f526 = 0;
            s->fn(0x100, e);
            return;
        }
        s->f52a = 0;
        data_021a98f8->f528 = 0;
        func_020a35dc(2, func_0209efe8((int)func_020a41f8));
        break;
    case 2:
        if (e[1] != 0) {
            s->f526 = 0;
            s->fn(0x100, e);
            return;
        }
        s->f50d = 0;
        data_021a98fc->f1316 = 0;
        s->fn(0x11, e);
        break;
    case 21:
        if (func_020a5458() == 0) return;
        s->fn(25, 0);
        break;
    case 0x80:
        switch (e[2]) {
        case 0x16:
            func_02093bfc();
            break;
        case 0x17:
            break;
        }
        break;
    default:
        s->fn(0x100, e);
        break;
    }
}
