typedef unsigned char u8;
typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    unsigned short counter;
} Record;
typedef struct {
    u8 pad0[0xe7];
    u8 state;
    u8 pad1[8];
    u8 id[0x10];
} Slot;
typedef struct {
    Slot slots[4];
} Work;
extern Work *data_ov004_02293c30;
extern void func_0209448c(int val, void *dest, unsigned int size);
extern int func_02044eec(Record *rec);
extern void *func_02043a78(Record *rec);
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern void func_ov004_021f8034(int index);

void func_ov004_021f81a4(void) {
    Record rec;
    int i;
    int k;
    void *id;

    func_0209448c(0, data_ov004_02293c30, 0x400);
    for (i = 0; i < 3; i++) {
        data_ov004_02293c30->slots[i].state = 0xff;
    }
    func_02044eec(&rec);
    id = func_02043a78(&rec);
    for (i = 0; i < 2; i++) {
        func_02094688(id, data_ov004_02293c30->slots[i].id, 0xe);
    }
    for (k = 0; k < 4; k++) {
        func_ov004_021f8034(k);
    }
}
