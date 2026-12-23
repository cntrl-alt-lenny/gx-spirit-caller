extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern void func_ov008_021ac128(void);
extern void func_ov008_021ac3f0(int count, int direction);
extern void func_ov008_021acdcc(void);
extern void func_ov008_021ace98(void);
extern void func_ov008_021acef4(void);
typedef struct { char pad[4]; unsigned short lo:8; unsigned short hi:8; unsigned short selected:8; unsigned short flags:8; } State;
typedef struct { unsigned short count; char pad[50]; } Entry;
typedef struct { char pad[0x55c]; int cancel; int confirm; } Context;
typedef struct { char pad[0xa60]; unsigned int limit; } Global;
typedef struct { char pad[0x18]; unsigned int total; } Total;
typedef struct { char pad[0x54]; unsigned short pressed; unsigned short repeat; } Input;
typedef struct { char pad[0x5a]; unsigned short count; } List;
extern State data_ov008_021b2ca0;
extern Entry data_ov008_021b267c[];
extern Context data_ov008_021b2660;
extern Global data_02104e6c;
extern Total data_ov008_021b2ca8;
extern Input data_02104acc;
extern List data_ov008_021b2b60;
int func_ov008_021ad44c(void) {
    if (func_02006160() != 0) {
        if (data_ov008_021b2ca0.lo + data_ov008_021b2ca0.hi == data_ov008_021b2ca0.selected) {
            if (data_ov008_021b267c[data_ov008_021b2ca0.selected].count != 0) {
                func_020371b8(0x3a, -1, 0, 1); return 1;
            } else { func_020371b8(0x43, -1, 0, 1); return 0; }
        } else if (data_ov008_021b2660.cancel != 0) {
            func_020371b8(0x42, -1, 0, 1); return 2;
        } else if (data_ov008_021b2660.confirm != 0) {
            if (data_ov008_021b2ca8.total > data_02104e6c.limit) {
                func_020371b8(0x43, -1, 0, 1); return 4;
            } else if ((int)data_ov008_021b2ca8.total > 0 && data_ov008_021b2ca8.total <= data_02104e6c.limit) {
                func_020371b8(0x3a, -1, 0, 1); return 3;
            }
        }
    } else if (func_02006178() != 0) {
        func_ov008_021acef4();
    } else if (data_02104acc.repeat & 0x10) {
        int max = data_ov008_021b2b60.count > 6 ? 5 : data_ov008_021b2b60.count - 1;
        if (max > data_ov008_021b2ca0.hi) {
            data_ov008_021b2ca0.hi = (unsigned short)(data_ov008_021b2ca0.hi + 1);
            func_020371b8(0x38, -1, 0, 1);
        } else if (data_ov008_021b2b60.count - 6 > data_ov008_021b2ca0.lo) {
            data_ov008_021b2ca0.lo = (unsigned short)(data_ov008_021b2ca0.lo + 1);
            func_ov008_021ac3f0(1, 1);
            func_020371b8(0x38, -1, 0, 1);
        }
    } else if (data_02104acc.repeat & 0x20) {
        if (data_ov008_021b2ca0.hi != 0) {
            data_ov008_021b2ca0.hi = (unsigned short)(data_ov008_021b2ca0.hi + 0xffff);
            func_020371b8(0x38, -1, 0, 1);
        } else if (data_ov008_021b2ca0.lo != 0) {
            data_ov008_021b2ca0.lo = (unsigned short)(data_ov008_021b2ca0.lo + 0xffff);
            func_ov008_021ac3f0(1, 0);
            func_020371b8(0x38, -1, 0, 1);
        }
    } else if (data_02104acc.pressed & 1) {
        data_ov008_021b2ca0.selected = (unsigned short)(data_ov008_021b2ca0.lo + data_ov008_021b2ca0.hi);
        if (data_ov008_021b267c[((State *)&data_ov008_021b2ca0)->selected].count != 0) {
            func_020371b8(0x3a, -1, 0, 1); return 1;
        } else { func_020371b8(0x43, -1, 0, 1); }
    } else if (data_02104acc.pressed & 2) {
        func_020371b8(0x42, -1, 0, 1); return 2;
    } else if (data_02104acc.pressed & 0x200) {
        if (data_ov008_021b267c[data_ov008_021b2ca0.lo + data_ov008_021b2ca0.hi].count != 0) {
            func_ov008_021acdcc(); func_020371b8(0x3a, -1, 0, 1);
        } else { func_020371b8(0x43, -1, 0, 1); }
    } else if (data_02104acc.pressed & 0x100) {
        if (data_ov008_021b267c[data_ov008_021b2ca0.lo + data_ov008_021b2ca0.hi].count != 0) func_ov008_021ace98();
        func_020371b8(0x43, -1, 0, 1);
    } else if (data_02104acc.pressed & 0x400) {
        if (data_ov008_021b2ca8.total > data_02104e6c.limit) {
            func_020371b8(0x43, -1, 0, 1); return 4;
        } else if ((int)data_ov008_021b2ca8.total > 0 && data_ov008_021b2ca8.total <= data_02104e6c.limit) {
            func_020371b8(0x3a, -1, 0, 1); return 3;
        }
    }
    func_ov008_021ac128(); return 0;
}


