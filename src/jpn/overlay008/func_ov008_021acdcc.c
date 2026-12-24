typedef struct {
    unsigned short pad[2];
    unsigned short value : 8;
    unsigned short upper : 8;
    unsigned short selected : 8;
    unsigned short flags : 8;
} State;
typedef struct { int pad[3]; unsigned int bits[2]; } Bits;
typedef struct { unsigned short count; unsigned char pad[50]; } Count;
typedef struct { unsigned int bits; unsigned char pad[48]; } Entry;
typedef struct { unsigned char pad[0x638]; int flag; } Context;
extern State gOv008_PackList;
extern Bits gOv008_CopiesPage;
extern Count data_ov008_021b267c[];
extern Entry data_ov008_021b2680[];
extern Entry data_ov008_021b2684[];
extern Context gOv008_Shop;
extern void Ov008_UpdateTotalPrice(void);
void Ov008_OrderAll(void) {
    int i;
    int count;
    int index;
    gOv008_CopiesPage.bits[1] = 0;
    gOv008_CopiesPage.bits[0] = 0;
    index = gOv008_PackList.upper + gOv008_PackList.value;
    count = data_ov008_021b267c[index].count;
    for (i = 0; i < count; i++) {
        gOv008_CopiesPage.bits[i / 32] |= 1 << (i % 32);
    }
    data_ov008_021b2680[index].bits = gOv008_CopiesPage.bits[0];
    data_ov008_021b2684[index].bits = gOv008_CopiesPage.bits[1];
    Ov008_UpdateTotalPrice();
    if (gOv008_Shop.flag == 0) gOv008_Shop.flag++;
}





