extern int func_0202e2a4();
extern void func_ov002_021b90e4(void *dst, void *src);
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];

typedef struct {
    unsigned int id : 13;
    unsigned int player : 1;
    unsigned int rest : 18;
} Slot;

void func_ov002_021c2960(Slot *s)
{
    int off = (s->player & 1) * 0x868;
    int *cnt = (int *)(data_ov002_022cf0a0 + off);
    char *dst = data_ov002_022cf08c + off + 0x418 + *cnt * 4;

    if (s->id == 0) {
        return;
    }
    if (func_0202e2a4() != 0) {
        return;
    }
    func_ov002_021b90e4(dst, s);
    *(int *)(data_ov002_022cf0a0 + off) += 1;
}
