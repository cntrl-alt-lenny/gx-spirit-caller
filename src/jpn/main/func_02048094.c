/* func_02048094: returns `data->p ? data->p->f_1c : 0`.
 * Same shape as func_02046948 on a different data global, different offset.
 */

typedef struct {
    char _pad[0x1c];
    int  f_1c;
} state_0219dc78_inner_t;

extern state_0219dc78_inner_t *data_0219db98;

int func_02048094(void) {
    return data_0219db98 ? data_0219db98->f_1c : 0;
}
