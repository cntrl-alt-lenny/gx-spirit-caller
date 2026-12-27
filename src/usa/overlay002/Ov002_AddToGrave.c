extern int Card_IsToken(int id);
extern void Ov002_CopyCardWord(void *dst, void *src);
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];

typedef struct {
    unsigned int id : 13;
    unsigned int player : 1;
    unsigned int rest : 18;
} Slot;

void Ov002_AddToGrave(Slot *s)
{
    int off = (s->player & 1) * 0x868;
    int *cnt = (int *)(data_ov002_022cf0a0 + off);
    char *dst = data_ov002_022cf08c + off + 0x418 + *cnt * 4;

    if (s->id == 0) {
        return;
    }
    if (Card_IsToken(s->id) != 0) {
        return;
    }
    Ov002_CopyCardWord(dst, s);
    *(int *)(data_ov002_022cf0a0 + off) += 1;
}
