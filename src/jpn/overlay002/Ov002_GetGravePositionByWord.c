extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];
extern int Ov002_CardWordsEqual(void *a, int b);

int Ov002_GetGravePositionByWord(int player, int id) {
    int off = (player & 1) * 0x868;
    unsigned int i = 0;
    if (i < *(unsigned int *)(data_ov002_022cf0a0 + off)) {
        char *p;
        char *base = data_ov002_022cf08c + off;
        p = base + 0x418;
        do {
            if (Ov002_CardWordsEqual(p, id) != 0)
                return i + 1;
            i++;
            p += 4;
        } while (i < *(unsigned int *)(base + 0x14));
    }
    return 0;
}
