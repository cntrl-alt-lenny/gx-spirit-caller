/* func_02046948: returns `data->p ? data->p->f_24 : 0` (null-checked deref). */

typedef struct {
    char _pad[0x24];
    int  f_24;
} state_0219daec_inner_t;

extern state_0219daec_inner_t *data_0219da0c;

int func_02046948(void) {
    return data_0219da0c ? data_0219da0c->f_24 : 0;
}
