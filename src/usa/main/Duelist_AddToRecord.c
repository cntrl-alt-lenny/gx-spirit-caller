extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int id);

void Duelist_AddToRecord(int id, int slot, int delta) {
    char *sw = GetSystemWork();
    int idx = Duelist_GetPerson(id) - 1;
    unsigned char *p = (unsigned char *)(sw + idx * 0x18 + 0x14);
    int v = p[slot] + delta;

    if (v > 255) {
        p[slot] = 255;
    } else if (v < 0) {
        p[slot] = 0;
    } else {
        p[slot] = v;
    }
}
