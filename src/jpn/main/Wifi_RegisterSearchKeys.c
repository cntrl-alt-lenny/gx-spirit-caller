typedef struct {
    int           active;
    unsigned char state;
    unsigned char mode;
    unsigned char data[0x12];
    unsigned char ctx[0x10];
} elem_02033d78_t;

extern int DwcMatch_RegisterIntKey(unsigned int id, unsigned char *name, unsigned char *value);
extern int DwcMatch_RegisterTextKey(unsigned int id, unsigned char *name, unsigned char *value);

void Wifi_RegisterSearchKeys(elem_02033d78_t *e, int n) {
    int i;

    for (i = 0; i < n; i++, e++) {
        if (e->active != 0) {
            if (e->mode == 0) {
                e->state = DwcMatch_RegisterIntKey(e->state, e->data, e->ctx);
            } else {
                e->state = DwcMatch_RegisterTextKey(e->state, e->data, e->ctx);
            }
            if (e->state == 0) {
                return;
            }
        }
    }
}
