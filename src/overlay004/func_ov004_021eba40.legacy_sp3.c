typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unk0;
    u8 length;
    u16 name[1];
} NameEntry;

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} Rect;

typedef struct BgText BgText;

extern const Rect data_ov004_022094a8;
extern u8 data_ov004_02293b90;
extern u8 data_ov004_02293b94;
extern void func_0209448c(int value, void *dest, int size);
extern void func_020944a4(const void *src, void *dest, int size);
extern void func_ov004_021e7958(void (*f)(void));
extern NameEntry *func_ov004_021e82b8(void);
extern void func_ov004_021e82e0(void (*f)(void));
extern void func_ov004_021eb690(void);
extern void func_ov004_021eb968(void);
extern void func_ov004_021eb9a4(void);
extern void func_ov004_021fedac(BgText *text);
extern void func_ov004_021fee8c(BgText *text, int x, int y, int width, int height, int color, int flags, const u16 *str);
extern BgText *func_ov004_021ff18c(int engine, int font);

void func_ov004_021eba40(void)
{
    u16 name[11];
    NameEntry *entry = func_ov004_021e82b8();
    BgText *text = func_ov004_021ff18c(0, 0);

    data_ov004_02293b94 = 0;
    data_ov004_02293b90 = 0;
    func_ov004_021eb9a4();
    func_0209448c(0, name, sizeof(name));
    func_020944a4(entry->name, name, entry->length << 1);
    func_ov004_021fee8c(text, data_ov004_022094a8.left, data_ov004_022094a8.top,
                        data_ov004_022094a8.right - data_ov004_022094a8.left,
                        data_ov004_022094a8.bottom - data_ov004_022094a8.top, 2, 0x480, name);
    func_ov004_021fedac(text);
    func_ov004_021e82e0(func_ov004_021eb690);
    func_ov004_021e7958(func_ov004_021eb968);
}
