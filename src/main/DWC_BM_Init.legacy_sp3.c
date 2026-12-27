#include <nitro/mi.h>
#include <nitro/math_crc.h>

typedef struct {
    unsigned char pad[0xe7];
    unsigned char flag;
    unsigned char tail[0x18];
} Entry;

extern void DWCi_BACKUPlSetWiFi(int a);
extern int DWCi_BACKUPlWriteAll(void *self);
extern int DWCi_BACKUPlRead(void *arg);
extern int DWCi_BACKUPlInit(unsigned short *p);
extern void initPage(Entry *base, int index);
extern int init(Entry *base);
extern int func_020447d8(void *self);
extern void func_02094688(const void *src, void *dst, int n);
extern void MATHi_CRC16InitTableRev(unsigned short *table, unsigned int polynomial);

typedef struct {
    unsigned char pad[0xef];
    unsigned char mask;
    unsigned char id[0xe];
    unsigned short checksum;
} Block;

int DWC_BM_Init(Block *self) {
    int valid[4];
    int i;
    int changed;
    Block *p;
    Block *q;
    int crc;

    MI_CpuFill8(self, 0, 0x700);
    if (DWCi_BACKUPlInit((unsigned short *)self) == 0) {
        return -10001;
    }
    MATHi_CRC16InitTableRev((unsigned short *)&self[5], 0xa001);
    if (DWCi_BACKUPlRead(self) == 0) {
        return -10001;
    }
    MI_CpuFill8(valid, 0, 0x10);
    p = self;
    q = self;
    for (i = 0; i < 3; i++) {
        crc = MATH_CalcCRC16((char *)self + 0x500, p, 0xfe);
        if (crc == self[i].checksum && func_020447d8(q) != 0) {
            valid[i] = 1;
        }
        p++;
        q++;
    }
    crc = MATH_CalcCRC16((char *)self + 0x500, (char *)self + 0x300, 0xfe);
    if (crc == self[3].checksum) {
        valid[3] = 1;
    }
    if (valid[0] && valid[1] && valid[2] && valid[3]) {
        DWCi_BACKUPlSetWiFi((int)self[0].id);
        return 0;
    }
    if (!valid[0] && !valid[1] && !valid[2] && !valid[3]) {
        init((Entry *)self);
        if (DWCi_BACKUPlWriteAll(self)) {
            return 0;
        }
        return -10000;
    }
    if (!(valid[0] && valid[1]) && !(valid[2] && valid[3])) {
        init((Entry *)self);
        if (DWCi_BACKUPlWriteAll(self)) {
            return 0;
        }
        return -10000;
    }
    if (!valid[0] && !valid[1]) {
        init((Entry *)self);
        if (DWCi_BACKUPlWriteAll(self)) {
            return -10003;
        }
        return -10000;
    }
    if (!valid[0]) {
        initPage((Entry *)self, 0);
        func_02094688(self[1].id, self[0].id, 0xe);
        self[0].mask = self[1].mask;
    } else if (!valid[1]) {
        initPage((Entry *)self, 1);
        func_02094688(self[0].id, self[1].id, 0xe);
        self[1].mask = self[0].mask;
    }
    DWCi_BACKUPlSetWiFi((int)self[0].id);
    if (!valid[2]) {
        initPage((Entry *)self, 2);
    }
    if (!valid[3]) {
        MIi_CpuClear16(0, &self[3], 0x100);
    }
    changed = 0;
    for (i = 0; i < 3; i++) {
        if (!valid[i] && (self[0].mask & (1 << i))) {
            self[0].mask &= ~(1 << i);
            changed = 1;
            self[1].mask = self[0].mask;
        }
    }
    if (!DWCi_BACKUPlWriteAll(self)) {
        return -10000;
    }
    if (changed) {
        return -10002;
    }
    return 0;
}
