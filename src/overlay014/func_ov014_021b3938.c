typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { signed char text[8]; } Format;
typedef struct { Format fmt; unsigned short colors[4]; } Blob;
typedef struct { char pad[0x54]; unsigned short raw; int changed; } Settings;
extern const Blob data_ov014_021b4bf8;
extern Settings data_ov014_022350f4;
extern state_t data_02102c90[];
extern int func_0208de4c(void);
extern void func_02094504(int, int, int);
extern void func_02001d0c(state_t *, int, int);
extern int func_0202c0c0(int);
extern void func_02004f58(int, int, int, int, int, int);
extern int OS_SPrintf(signed char *, const signed char *, ...);
extern int func_020054a4(signed char *, int);

void func_ov014_021b3938(void *self, int which) {
    int offset = 0;
    unsigned short value = 0;
    int message = 0;
    Format fmt = data_ov014_021b4bf8.fmt;
    signed char buf[8];
    int dest; int text; int x;
    switch (which) {
    case 0:
        offset = 0x78;
        value = (unsigned int)(data_ov014_022350f4.raw << 24) >> 24;
        message = 0x6a7;
        break;
    case 1:
        value = (unsigned int)(data_ov014_022350f4.raw << 16) >> 24;
        message = 0x6a6;
        offset = 0xdc;
        break;
    }
    dest = func_0208de4c() + (offset << 5);
    func_02094504(0, dest, 0xc80);
    func_02001d0c(data_02102c90, 0x14, 5);
    text = func_0202c0c0(message);
    func_02004f58((unsigned int)data_02102c90, text, dest, 4, 4, 0xc);
    OS_SPrintf(buf, fmt.text, value);
    x = func_020054a4(buf, 0xc);
    x = (0xa0 - x) / 2;
    func_02004f58((int)data_02102c90, (int)buf, dest, x, 0x14, 0xc);
}



