/* CPS_SocRelease: null-checked clear of `(*data->ptr_4)->f_a4_ptr`.
 *
 * Same `data_021a62f0.ptr_4` chain as CPS_SocUnRegister, but
 * with a null-check on the pointer field at +0xa4 before zero-ing
 * its target.
 */

typedef struct {
    char  _pad[0xa4];
    int  *f_a4;
} child_a4_t;

typedef struct {
    char        _pad[0x4];
    child_a4_t *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t data_021a62f0;

void CPS_SocRelease(void) {
    int *q = data_021a62f0.ptr_4->f_a4;
    if (q != 0) *q = 0;
}
