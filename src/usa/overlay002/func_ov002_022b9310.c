typedef struct CardView CardView;

extern char data_ov002_022cf0cc[];
extern int Card_IsMonster(int id);
extern CardView *func_ov002_022bdce0(int id);

CardView *func_ov002_022b9310(void *unused, int id, int arg2, int player, int stackArg) {
    CardView *result;

    if (Card_IsMonster(id) == 0 && player >= 0 && stackArg >= 0) {
        if (!((*(unsigned int *)(data_ov002_022cf0cc + (player & 1) * 0x868 + stackArg * 20) >> 10) & 1)) {
            id = 0x1362;
        }
    }

    result = func_ov002_022bdce0(id);
    if (arg2 == 0)
        return result;
    if (result != 0)
        return result;

    return func_ov002_022bdce0((Card_IsMonster(id) != 0) ? 0xfe0 : 0x1362);
}
