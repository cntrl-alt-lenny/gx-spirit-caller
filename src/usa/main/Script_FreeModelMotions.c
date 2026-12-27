typedef struct {
    short h0;
    unsigned char b2;
    unsigned char fl;
    char pad4[6];
    unsigned short ha;
    char padc[4];
} Slot;

typedef struct {
    char pad0[0x100];
    Slot s[7];
} Obj;

extern int Script_FreeMotionSlot(int index);

int Script_FreeModelMotions(Obj *o) {
    int i;
    unsigned char *fp = (unsigned char *)o + 0x103;

    for (i = 0; i < 6; i++, fp += 16) {
        if (o->s[i].h0 >= 0) {
            Script_FreeMotionSlot(o->s[i].h0);
            o->s[i].h0 = -1;
            *fp &= ~1;
        }
    }
    o->s[6].ha &= ~1;
    return 1;
}
