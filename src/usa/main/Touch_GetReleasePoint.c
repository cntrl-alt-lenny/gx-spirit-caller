/* Touch_GetReleasePoint: copy `data_02103c94[0x18]` to `*r0` and `data_02103c94[0x1c]`
 * to `*r1`. Same shape as Touch_GetPoint, different offsets.
 */

typedef struct {
    char _pad[0x18];
    int  f_18;
    int  f_1c;
} state_02103d74_t;

extern state_02103d74_t data_02103c94;

void Touch_GetReleasePoint(int *out_a, int *out_b) {
    *out_a = data_02103c94.f_18;
    *out_b = data_02103c94.f_1c;
}
