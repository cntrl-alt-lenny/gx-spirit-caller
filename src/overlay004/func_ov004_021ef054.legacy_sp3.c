typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    void *background;
    void *cursor;
    u8 digits[12];
    u8 octet;
    u8 result;
} AddressEntry;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    Point pos;
    Point size;
} Area;

extern AddressEntry *data_ov004_02293bbc;
extern Point data_ov004_02209570;
extern Area data_ov004_0220957c;
extern u8 data_ov004_02209584[];
extern void func_ov004_021fedac(void *);
extern void func_ov004_021fee74(void *, int);
extern void func_ov004_021fee8c(void *, int, int, int, int, int, int, u16 *);

void func_ov004_021ef054(void) {
    Area area = data_ov004_0220957c;
    u16 text[2];
    int i;

    area.size = data_ov004_02209570;
    func_ov004_021fee74(data_ov004_02293bbc->background, 0);
    text[1] = 0;
    for (i = 0; i < 12; i++) {
        text[0] = data_ov004_02293bbc->digits[i];
        area.pos.x = data_ov004_02209584[i];
        func_ov004_021fee8c(data_ov004_02293bbc->background, area.pos.x, area.pos.y, area.size.x, area.size.y, 2, 0x480, text);
    }
    func_ov004_021fedac(data_ov004_02293bbc->background);
}
