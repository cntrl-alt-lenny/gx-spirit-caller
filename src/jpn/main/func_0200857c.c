/* func_0200857c: returns 1 iff `data_02104e5c.f_c >= 0` (signed). */

typedef struct {
    char _pad[0xc];
    int  f_c;
} state_02104f3c_t;

extern state_02104f3c_t data_02104e5c;

int func_0200857c(void) {
    return data_02104e5c.f_c >= 0;
}
