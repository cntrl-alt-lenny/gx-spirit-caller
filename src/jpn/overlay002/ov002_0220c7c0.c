/* func_ov002_0220c7c0: returns 1 iff `f_1c + f_884` of
 * `data_ov002_022cf08c` is non-zero.
 *
 * mwcc folds the "add then test for non-zero" into `adds` (flag-setting
 * variant) and a predicated mov pair.
 */

typedef struct {
    char _pad_1c[0x1c];
    int  f_1c;
    char _pad_884[0x884 - 0x1c - 4];
    int  f_884;
} state_022cf16c_t;

extern state_022cf16c_t data_ov002_022cf08c;

int func_ov002_0220c7c0(void) {
    return (data_ov002_022cf08c.f_1c + data_ov002_022cf08c.f_884) != 0;
}
