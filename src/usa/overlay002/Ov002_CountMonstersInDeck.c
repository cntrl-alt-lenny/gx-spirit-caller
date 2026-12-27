typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Entry;

extern char data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern int Card_IsMonster(int id);

int Ov002_CountMonstersInDeck(int idx)
{
    int off = (idx & 1) * 0x868;
    unsigned int i = 0;
    int cnt = 0;
    Entry *p;
    char *base;

    if (i < *(unsigned int *)(data_ov002_022cf09c + off)) {
        base = data_ov002_022cf08c + off;
        p = (Entry *)(base + 0x260);
        do {
            if (Card_IsMonster(p->id) != 0) {
                cnt++;
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(base + 0x10));
    }
    return cnt;
}
