/* func_02006110: copy `data_02103c94[0x10]` to `*r0` and `data_02103c94[0x14]`
 * to `*r1`. Same shape as func_020060f4, different offsets.
 */

typedef struct {
    char _pad[0x10];
    int  f_10;
    int  f_14;
} state_02103d74_t;

extern state_02103d74_t data_02103c94;

void func_02006110(int *out_a, int *out_b) {
    *out_a = data_02103c94.f_10;
    *out_b = data_02103c94.f_14;
}
