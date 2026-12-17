typedef unsigned int u32;
typedef unsigned short u16;
typedef enum {
    BG_CHAR_BASE_0x08000 = 2,
    BG_CHAR_BASE_0x14000 = 5
} BgCharBase;
typedef struct {
    void *resource;
    u32 unk4, unk8, unkc;
    u16 unk10, unk12;
    unsigned short f14:4, flag14:1, rest14:11;
    u16 f16;
    unsigned px:7, py:7, mode:3, rest18:15;
    unsigned a:8, b:8, rest1c:16;
    u32 unk20, unk24;
} Obj;
struct Global {
    char pad[0xc];
    void *task;
    char pad10[0x24];
    unsigned flags;
};
struct State {
    int pad;
    void *task;
    void *palette;
    int gap[4];
    int scroll;
    unsigned settingsLow:4, settings:8, settingsHigh:20;
    unsigned low:26, type:4, high:2;
    unsigned first:8, second:8, third:5, kind:4, rest:7;
    unsigned flags;
};
extern struct Global data_ov000_021c758c;
extern struct State data_ov000_021c7594;
extern char data_ov000_021c7840[], data_ov000_021c7a40[];
extern void Task_Invoke(void *p);
extern void Task_InvokeLocked(void *p);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Copy32(void *src, void *dst, unsigned int size);
extern int func_0201d47c(Obj *o);
extern int func_0201e5b8(Obj *o);
extern void *func_02006c0c(void *, int, int);
extern int func_0201d4b4(int sel);
extern int func_0201d530(int sel);
extern char *func_0201d620(void *self, unsigned int tag);
extern void func_02094504(unsigned value, int dest, unsigned size);
extern void func_ov000_021ab4bc(int idx, int val);
extern void func_ov000_021ab4ec(int idx, int val);
extern void func_ov000_021af780(void);
extern void func_ov000_021af7a8(void);
extern void func_ov000_021b11ac(int a, int b, int c, unsigned int mode, char *buf);

#define BG0 (*(volatile u16 *)0x04001008)
#define BG1 (*(volatile u16 *)0x0400100a)

void func_ov000_021b074c(int a, int b, int c) {
    struct State *s = &data_ov000_021c7594;
    BgCharBase base0 = BG_CHAR_BASE_0x14000;
    BgCharBase base1 = BG_CHAR_BASE_0x08000;
    Obj o;
    char buffer[32];
    char *pal;

    data_ov000_021c758c.flags &= ~0x800000;
    if (data_ov000_021c758c.task) {
        Task_Invoke(s->task);
        Task_Invoke(s->palette);
        s->palette = 0;
        s->task = 0;
    }
    s->scroll = 0;
    *(volatile u32 *)0x04001010 = 0;
    switch (b) {
    case 0x40:
        func_ov000_021af780();
        break;
    case 0x33:
        func_ov000_021af7a8();
        break;
    default:
        s->settings = 0;
        s->type = 0;
        break;
    }
    s->first = a;
    s->second = b;
    s->third = c;
    s->kind = s->type;
    func_ov000_021b11ac(a, b, c, 0, buffer);
    BG0 = (BG0 & 0x43) | 0x680 | (base0 << 2) | 0x2000;
    func_02094504(0, func_0201d4b4(5) + 0x800, 0x800);
    func_02094504(0, func_0201d530(5), 0x20);
    func_0201d47c(&o);
    o.resource = func_02006c0c(buffer, 4, 0);
    o.f14 = 5;
    o.px = 0;
    o.py = 0;
    o.unk8 = 0;
    o.unkc = 0;
    o.unk10 = 0;
    o.flag14 = 1;
    o.mode = 7;
    func_0201e5b8(&o);
    BG0 = (BG0 & ~3) | 2;
    pal = func_0201d620(o.resource, 0x50414c54);
    Copy32(pal + 12, data_ov000_021c7840, 0x200);
    Copy32(pal + 12, data_ov000_021c7a40, 0x200);
    s->flags |= 0xc00000;
    Task_InvokeLocked(o.resource);
    switch (s->type) {
    case 1:
    case 2:
    case 3:
    case 4:
        BG1 = (BG1 & 0x43) | 0x780 | (base1 << 2) | 0x2000;
        func_ov000_021b11ac(a, b, c, s->type, buffer);
        func_02094504(0, func_0201d4b4(6), 0x800);
        func_0201d47c(&o);
        o.resource = func_02006c0c(buffer, 4, 0);
        o.f14 = 6;
        o.px = 0;
        o.py = 0;
        o.unk8 = 0;
        o.unkc = 0;
        o.unk10 = 0x200;
        o.flag14 = 1;
        o.mode = 7;
        func_0201e5b8(&o);
        s->task = o.resource;
        func_ov000_021ab4bc(1, 2);
        s->flags |= 0x200000;
        BG1 = (BG1 & ~3) | 3;
        pal = func_0201d620(o.resource, 0x50414c54);
        s->palette = Task_PostLocked(0x200, 4, 0);
        Copy32(pal + 12, s->palette, 0x200);
        break;
    case 0:
    default:
        func_ov000_021ab4ec(1, 2);
        s->task = 0;
        s->flags &= ~0x200000;
        break;
    }
}
