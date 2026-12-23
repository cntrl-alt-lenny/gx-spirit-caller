typedef unsigned int u32;
struct View021ccf8c {
    char _pad1[0x238];
    u32 f238;
    u32 f23c;
    char _pad2[0x26c - 0x23c - 4];
    u32 f26c;
    u32 f270;
    char _pad3[0x2ac - 0x270 - 4];
    u32 f2ac;
};
extern struct View021ccf8c data_ov011_021d3f20;
extern void func_ov011_021cc940(void);
extern void Bg_SetScroll(void);

void func_ov011_021ccec8(void) {
    data_ov011_021d3f20.f238 = data_ov011_021d3f20.f26c - 0x80000;
    data_ov011_021d3f20.f23c = data_ov011_021d3f20.f270 - 0x60000;
    func_ov011_021cc940();
    Bg_SetScroll();
    data_ov011_021d3f20.f2ac = data_ov011_021d3f20.f2ac & ~0xff00000;
}
