typedef struct {
    char pad0[0x14];
    int window;
} Ov004Screen;

extern unsigned short data_ov004_0220ad50[];
extern Ov004Screen *data_ov004_02293bd4;
extern void func_020aeda4(int a0, int a1, int a2, ...);
extern void func_ov004_021feec4(int window, int x, int y, int color, int flags,
                                unsigned short *text, int font);

void func_ov004_021f109c(unsigned char *addr, int row)
{
    unsigned short text[0x10];

    func_020aeda4((int)text, 0x10, (int)data_ov004_0220ad50, addr[0], addr[1], addr[2], addr[3]);
    func_ov004_021feec4(data_ov004_02293bd4->window, 0x5f, row * 0x1d + 8, 2, 7, text, 1);
}
