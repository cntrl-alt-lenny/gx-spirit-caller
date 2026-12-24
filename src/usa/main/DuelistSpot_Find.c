typedef struct {
    unsigned int a : 8;
    unsigned int b : 4;
    unsigned int c : 8;
    unsigned int rest : 12;
} Entry;

extern Entry data_020c590c[1];
extern int Story_GetChapter(void);
extern int Story_GetPart(void);

Entry *DuelistSpot_Find(int c) {
    int a = Story_GetChapter();
    int b = Story_GetPart();
    unsigned int i;
    Entry *p = data_020c590c;

    for (i = 0; i < 1; i++, p++) {
        if (p->a == a && p->b == b && p->c == c) {
            return p;
        }
    }
    return 0;
}
