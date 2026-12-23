typedef struct {
    unsigned short pad[2];
    unsigned short value : 8;
    unsigned short upper : 8;
    unsigned short selected : 8;
    unsigned short flags : 8;
} State;
typedef struct {
    unsigned char pad0[0x55c];
    int right, left;
    unsigned char pad1[0xd0];
    unsigned int bits;
} Context;
typedef struct { unsigned short count; unsigned char pad[50]; } Entry;
extern State data_ov008_021b2ca0;
extern Context data_ov008_021b2660;
extern unsigned short data_ov008_021b2b60[];
extern Entry data_ov008_021b267c[];
extern void func_020060f4(int *out_a, int *out_b);
extern unsigned int func_02006148(void);
extern int func_ov008_021aa498(int a0, int a1, int a2, int a3);
extern void func_ov008_021ac3f0(int count, int direction);
extern void func_ov008_021acc24(int x);
extern void func_ov008_021accf0(int x);
extern void func_ov008_021acdcc(void);
extern void func_ov008_021ace98(void);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern int func_ov008_021b1dbc(void);
void func_ov008_021acef4(void) {
    int x, y;
    int count, step, end;
    func_020060f4(&x, &y);
    if (func_ov008_021aa498(2,164,44,190)) {
        if (func_02006148()) data_ov008_021b2660.left = 1;
        data_ov008_021b2660.bits |= 2;
    } else data_ov008_021b2660.left = 0;
    if (func_ov008_021aa498(227,164,253,190)) {
        if (func_02006148()) data_ov008_021b2660.right = 1;
        data_ov008_021b2660.bits |= 1;
    } else data_ov008_021b2660.right = 0;
    if (data_ov008_021b2b60[45] > 6) {
        if (func_ov008_021aa498(19,126,40,150)) {
            data_ov008_021b2660.bits |= 16;
            if (data_ov008_021b2b60[44] == 0) {
                if (data_ov008_021b2ca0.value != 0) {
                    data_ov008_021b2ca0.value--;
                    func_ov008_021ac3f0(1,0);
                    data_ov008_021b2b60[44] = 8;
                }
            } else data_ov008_021b2b60[44]--;
        }
        if (func_ov008_021aa498(2,65,10,81)) {
            if (data_ov008_021b2b60[44] == 0) {
                if (data_ov008_021b2ca0.value != 0) {
                    data_ov008_021b2ca0.value--;
                    func_ov008_021ac3f0(1,0);
                    data_ov008_021b2b60[44] = 8;
                }
            } else data_ov008_021b2b60[44]--;
        }
        if (func_ov008_021aa498(214,126,235,150)) {
            data_ov008_021b2660.bits |= 32;
            if (data_ov008_021b2b60[44] == 0) {
                if (data_ov008_021b2ca0.value < data_ov008_021b2b60[45] - 6) {
                    data_ov008_021b2ca0.value = (unsigned short)(data_ov008_021b2ca0.value + 1);
                    func_ov008_021ac3f0(1,1);
                    data_ov008_021b2b60[44] = 8;
                }
            } else data_ov008_021b2b60[44]--;
        }
        if (func_ov008_021aa498(246,65,254,81)) {
            if (data_ov008_021b2b60[44] == 0) {
                if (data_ov008_021b2ca0.value < data_ov008_021b2b60[45] - 6) {
                    data_ov008_021b2ca0.value = (unsigned short)(data_ov008_021b2ca0.value + 1);
                    func_ov008_021ac3f0(1,1);
                    data_ov008_021b2b60[44] = 8;
                }
            } else data_ov008_021b2b60[44]--;
        }
        if (func_ov008_021aa498(40,126,214,150)) {
            data_ov008_021b2660.bits |= 256;
            func_ov008_021acc24(x);
            data_ov008_021b2b60[44] = 0;
        }
    }
    count = data_ov008_021b2b60[45];
    if ((unsigned int)count > 6) count = 6;
    step = 240 / (count * 2);
    end = step + 8;
    end += step * count * 2;
    end -= 16;
    if (func_ov008_021aa498(step - 8,36,end,100)) {
        if (func_02006148()) {
            data_ov008_021b2ca0.selected = (unsigned short)(data_ov008_021b2ca0.value + data_ov008_021b2ca0.upper);
        }
        func_ov008_021accf0(x);
    } else data_ov008_021b2ca0.selected = 26;
    if (func_ov008_021aa498(46,164,72,190)) {
        data_ov008_021b2660.bits |= 4;
        if (func_02006148()) {
            if (data_ov008_021b267c[data_ov008_021b2ca0.value + data_ov008_021b2ca0.upper].count != 0) {
                func_ov008_021acdcc();
                func_020371b8(58,-1,0,1);
            } else func_020371b8(67,-1,0,1);
        }
    }
    if (func_ov008_021aa498(74,164,100,190)) {
        data_ov008_021b2660.bits |= 8;
        if (func_02006148()) {
            if (data_ov008_021b267c[data_ov008_021b2ca0.value + data_ov008_021b2ca0.upper].count != 0) {
                func_ov008_021ace98();
                func_020371b8(67,-1,0,1);
            }
        }
    }
    if (!func_ov008_021b1dbc()) return;
    if (!func_ov008_021aa498(227,0,256,20)) return;
    data_ov008_021b2660.bits |= 1024;
}
