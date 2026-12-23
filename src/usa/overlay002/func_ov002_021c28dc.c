extern int func_0202e1e0(int a);
extern int func_ov002_021babc8(int a, int b, int c);
extern char data_ov002_022cf08c[];

void func_ov002_021c28dc(int player, int arg)
{
    int i;
    int end;
    char *p;

    if (func_0202e1e0(arg) != 0) {
        i = 0;
        end = 4;
    } else {
        i = 5;
        end = 9;
    }
    if (i > end) {
        return;
    }
    p = data_ov002_022cf08c + (player & 1) * 0x868 + i * 0x14;
    do {
        if (func_ov002_021babc8(player, i, arg) != 0) {
            *(unsigned int *)(p + 0x40) |= 0x20;
        }
        i++;
        p += 0x14;
    } while (i <= end);
}
