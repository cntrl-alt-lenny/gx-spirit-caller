extern unsigned int Card_GetAttribute(int id);
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];

typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Slot;

int func_ov002_021bd300(int player, int target)
{
    unsigned int i;
    int count;
    int off = (player & 1) * 0x868;
    Slot *p;
    char *base;

    i = count = 0;
    if (i < *(unsigned int *)(data_ov002_022cf0a0 + off)) {
        base = data_ov002_022cf08c + off;
        p = (Slot *)(base + 0x418);
        do {
            if (target == Card_GetAttribute(p->id)) {
                count++;
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
    return count;
}
