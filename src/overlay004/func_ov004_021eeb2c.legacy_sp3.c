typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    unsigned int position;
    u16 tile : 10;
    u16 priority : 2;
    u16 palette : 4;
} Sprite;

typedef struct {
    void *background;
    Sprite *cursor;
    u8 name[33];
    u8 length;
} NameEntry;

extern const u8 data_ov004_02209540[2];
extern NameEntry *data_ov004_02293bb8;
extern int func_ov004_021e3834(int, int, int);
extern void func_ov004_021e3ac0(int);
extern void func_ov004_021e3e68(int);
extern void func_ov004_021e78e0(int *, int *);
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021ee398(void);
extern void func_ov004_021ee414(void);
extern void func_ov004_021ee9f8(void);
extern void func_ov004_021eea54(void);
extern void func_ov004_021f882c(u8 *);
extern Sprite *func_ov004_021fe7f0(int, int);
extern void *func_ov004_021ff18c(int, int);
extern void *func_ov004_021ff97c(unsigned int, int);
extern int func_ov004_02200740(const u8 *, int);

void func_ov004_021eeb2c(void) {
    int mode;
    int option;
    u8 messages[2] = {data_ov004_02209540[0], data_ov004_02209540[1]};

    data_ov004_02293bb8 = func_ov004_021ff97c(sizeof(NameEntry), 4);
    func_ov004_021e78e0(&mode, &option);
    if (mode == 0) {
        func_ov004_021f882c(data_ov004_02293bb8->name);
        data_ov004_02293bb8->length = func_ov004_02200740(data_ov004_02293bb8->name, 0x20);
    }
    func_ov004_021eea54();
    func_ov004_021e3e68(mode + 9);
    if (option == 1) {
        func_ov004_021e3834(0x35, -1, 0);
    } else {
        func_ov004_021e3834(messages[mode], -1, 0);
    }
    func_ov004_021e3ac0(2);
    data_ov004_02293bb8->background = func_ov004_021ff18c(0, 0);
    data_ov004_02293bb8->cursor = func_ov004_021fe7f0(0, 0x3e);
    data_ov004_02293bb8->cursor->priority = 3;
    func_ov004_021ee398();
    func_ov004_021ee414();
    func_ov004_021e7958(func_ov004_021ee9f8);
}
