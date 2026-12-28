typedef struct {
    char         _pad[0x440];
    unsigned int bits[];
} flags_02034270_t;

extern flags_02034270_t *Wifi_GetLinkTask(void);

/* The callback for a friend's status; ignores the location. */
void Wifi_UpdateLinkTaskBit(int idx, int set, char *location) {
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
