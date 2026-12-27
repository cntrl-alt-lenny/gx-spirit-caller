typedef struct {
    char         _pad[0x440];
    unsigned int bits[];
} flags_02034270_t;

extern flags_02034270_t *Wifi_GetLinkTask(void);

void func_02034220(int idx, int set) {
    flags_02034270_t *f = Wifi_GetLinkTask();

    if (f == 0) {
        return;
    }
    if (set != 0) {
        f->bits[idx / 32] |= 1 << (idx % 32);
    } else {
        f->bits[idx / 32] &= ~(1 << (idx % 32));
    }
}
