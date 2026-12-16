typedef union { unsigned int word; struct { unsigned int lo:17, f_a:4, f_b:4, hi:7; } b; } bitfield_24_t;
typedef struct { char _pad0[0x24]; bitfield_24_t f_24; } obj_t;
typedef struct { unsigned int a,b; unsigned char _pad8[0x14]; struct { unsigned int low8:8; unsigned int:24; }; unsigned char _pad20[4]; struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; }; } state_t;
typedef struct { unsigned int f_0,f_4; } Dims02001e94;
extern void func_02001cd0(obj_t *, unsigned int, unsigned int);
extern void func_02001d0c(state_t *, int, int);
extern void func_02001d68(int);
extern void func_02001e94(Dims02001e94 *, unsigned short *, int, int);
/* The string argument of func_02005374 and func_ov000_021add24 is declared as
 * the pointer it is; their own definitions spell it int. With int and a cast
 * here the compiler makes a second copy of the buffer address. */
extern void func_02005374(void *, char *, int, int, int, int);
extern int func_0201d4b4(int);
extern int func_0201d530(int);
extern void func_02094504(int, int, int);
extern char *func_020a6afc(char *, signed char *);
extern void func_ov000_021ab4bc(int, int);
extern int func_ov000_021add24(char *, int, int);
extern char *func_ov000_021adf18(char *, int, char *);
typedef struct { unsigned int pad; unsigned int mode:3; unsigned int:29; } ModeState;
extern ModeState data_02104f4c;
typedef struct { unsigned int:21; unsigned int value:2; unsigned int:9; } Flags;
typedef struct { char pad[0x2a0]; int enabled; Flags flags; } State;
extern State data_ov000_021c758c;
typedef struct { short x,y; char pad[4]; } Entry;
typedef struct { char pad[8]; Entry rows[4]; } Layout;
extern Layout data_ov000_021b56b4[];
extern char data_ov000_021c75c4[];
void func_ov000_021adfc4(char *text, char *lines) {
    char storage[0x40];
    char *buf;
    int vram;
    int next;
    char *m;
    Layout *layout;
    int offset;
    int destAddr;
    unsigned int i;
    int tile;

    layout = &data_ov000_021b56b4[data_ov000_021c758c.flags.value];
    m = data_ov000_021c75c4;

    if (data_ov000_021c758c.enabled) offset = *(int *)(m+0x268) + 0x100;
    else offset = 0x20;
    func_02094504(0, func_0201d4b4(2), 0x800);
    func_02094504(0, offset + func_0201d530(2), 0x2800);
    if (text) {
        vram = func_0201d530(2);
        func_02001d0c((state_t *)(m+0x1e0), 0x20, 2);
        func_02001d68(data_02104f4c.mode);
        func_02001cd0((obj_t *)(m+0x1e0), 15, 5);
        func_02005374(m+0x1e0, text, offset+vram, func_ov000_021add24(text,12,0x100),2,12);
        func_02001e94((Dims02001e94 *)(m+0x1e0), (unsigned short *)func_0201d4b4(2), offset>>5,13);
    }
    if (lines) {
        next = offset + 0x800;
        destAddr = next + func_0201d530(2);
        func_020a6afc(m+0x9c, (signed char *)lines);
        i = 0;
        if (i < ((Flags *)(m+0x26c))->value+2) {
            tile = next>>5;
            do {
                unsigned short *dest;
                buf = storage;
                func_02001d0c((state_t *)(m+0x214),0x20,2);
                func_02001d68(data_02104f4c.mode);
                func_02001cd0((obj_t *)(m+0x214),15,5);
                func_ov000_021adf18(lines,i,buf);
                func_02005374(m+0x214,buf,destAddr,func_ov000_021add24(buf,12,0x100),(layout->rows[i].y&7)+1,12);
                dest = (unsigned short *)func_0201d4b4(2);
                dest += ((layout->rows[i].y+7)>>3)*32+((layout->rows[i].x+7)>>3);
                func_02001e94((Dims02001e94 *)(m+0x214),dest,tile,13);
                i++;
                destAddr += 0x800;
                tile += 0x40;
            } while (i < ((Flags *)(m+0x26c))->value+2);
        }
    }
    func_ov000_021ab4bc(0,4);
}
