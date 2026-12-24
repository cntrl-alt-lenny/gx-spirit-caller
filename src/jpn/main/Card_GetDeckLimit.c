typedef struct {
    unsigned short key;
    unsigned short val;
} Ent;

extern Ent data_020be72c[];
extern Ent data_020be72e[];

int Card_GetDeckLimit(int key) {
    unsigned int i;
    for (i = 0; i < 0x62; i++) {
        if (key == data_020be72c[i].key) {
            return data_020be72e[i].key;
        }
    }
    return 3;
}
