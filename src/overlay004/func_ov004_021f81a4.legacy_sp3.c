#include "ov004_wifi.h"

typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    unsigned short counter;
} Record;
extern int func_02044eec(Record *rec);
extern void *func_02043a78(Record *rec);

void func_ov004_021f81a4(void) {
    Record rec;
    int i;
    int k;
    void *id;

    func_0209448c(0, data_ov004_02293c30, 0x400);
    for (i = 0; i < 3; i++) {
        data_ov004_02293c30->pages[i].data.status = 0xff;
    }
    func_02044eec(&rec);
    id = func_02043a78(&rec);
    for (i = 0; i < 2; i++) {
        func_02094688(id, data_ov004_02293c30->pages[i].owner, 0xe);
    }
    for (k = 0; k < 4; k++) {
        func_ov004_021f8034(k);
    }
}
