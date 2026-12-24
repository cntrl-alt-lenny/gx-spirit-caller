typedef struct {
    unsigned short pad0[2];
    unsigned short low : 8;
    unsigned short high : 8;
} Selection;
typedef struct {
    int pad0[3];
    unsigned int bits[2];
} Marks;
typedef struct {
    unsigned int bits;
    unsigned char pad4[48];
} Entry;

extern Selection gOv008_PackList;
extern Marks gOv008_CopiesPage;
extern Entry data_ov008_021b2680[];
extern Entry data_ov008_021b2684[];
extern void Ov008_UpdateTotalPrice(void);

/* Clear the marks of the selected record, there and in the current set. EUR also notes its number. */
void Ov008_OrderNone(void) {
    int index;

    gOv008_CopiesPage.bits[0] = gOv008_CopiesPage.bits[1] = 0;
    index = gOv008_PackList.low + gOv008_PackList.high;
    data_ov008_021b2680[index].bits = 0;
    data_ov008_021b2684[index].bits = 0;
    Ov008_UpdateTotalPrice();
}
