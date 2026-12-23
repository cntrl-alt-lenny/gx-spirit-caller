/* func_ov008_021ad96c: similar to func_ov008_021aa4f8 — calls
 * func_ov008_021ad8e8 and stores the result into
 * data_ov008_021b2ca8.f_18.
 */

extern int func_ov008_021ad8e8(void);

typedef struct {
    char _pad[0x18];
    int  f_18;
} ov008_021b2dc8_t;

extern ov008_021b2dc8_t data_ov008_021b2ca8;

void func_ov008_021ad96c(void) {
    data_ov008_021b2ca8.f_18 = func_ov008_021ad8e8();
}
