/* Touch_GetPoint: copy `data_02103c94[0]` to `*r0` and `data_02103c94[4]` to `*r1`. */

typedef struct {
    int f_0;
    int f_4;
} state_02103d74_pair_t;

extern state_02103d74_pair_t data_02103c94;

void Touch_GetPoint(int *out_a, int *out_b) {
    *out_a = data_02103c94.f_0;
    *out_b = data_02103c94.f_4;
}
