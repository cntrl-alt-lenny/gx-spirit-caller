/* func_ov002_0220b750: returns 1 iff `data_ov002_022cd314.f_8 == 0`. */

typedef struct {
    char _pad[0x8];
    int  f_8;
} state_022cd3f4_t;

extern state_022cd3f4_t data_ov002_022cd314;

int func_ov002_0220b750(void) {
    return data_ov002_022cd314.f_8 == 0;
}
