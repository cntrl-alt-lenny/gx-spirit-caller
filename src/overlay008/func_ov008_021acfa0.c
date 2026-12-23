/* func_ov008_021acfa0: clear the marks of the selected record, there and in the current set.
 *
 * The records are part of the 0x640-byte object at data_ov008_021b2780, which func_ov008_021aa94c
 * clears in one go. As arrays of their own they do not give the original code. */
typedef struct {
    unsigned short pad0[2];
    unsigned short low : 8;
    unsigned short high : 8;
    unsigned short selected : 8;
    unsigned short flags : 8;
} Selection;
typedef struct { int pad0[3]; unsigned int bits[2]; } Marks;
typedef struct { unsigned short count; unsigned int bits[2]; unsigned char padc[0x28]; } Record;
typedef struct { unsigned char pad0[0x1c]; Record records[26]; unsigned char pad564[0xdc]; } Screen;

extern Selection data_ov008_021b2dc0;
extern Marks data_ov008_021b2dc8;
extern Screen data_ov008_021b2780;
extern void func_ov008_021ada90(void);

void func_ov008_021acfa0(void) {
    int index;

    data_ov008_021b2dc8.bits[0] = data_ov008_021b2dc8.bits[1] = 0;
    index = data_ov008_021b2dc0.low + data_ov008_021b2dc0.high;
    data_ov008_021b2780.records[index].bits[0] = 0;
    data_ov008_021b2780.records[index].bits[1] = 0;
    data_ov008_021b2dc0.selected = index;
    func_ov008_021ada90();
}
