typedef struct {
    int w0;
    char pad4[0x10];
    int w14;
    int w18;
    char pad1c[8];
    int w24;
} State;

extern State data_0219ac68;
extern void func_0202d140(int a);
extern void func_020371b8(int a, int b, int c, int d);

void func_0202cdd0(void) {
    if (data_0219ac68.w0 != 0 && data_0219ac68.w24 != 0 && data_0219ac68.w18 != 0) {
        if (data_0219ac68.w14 == 0) {
            func_0202d140(1);
            func_020371b8(0x35, -1, 0, 1);
        }
    }
}
