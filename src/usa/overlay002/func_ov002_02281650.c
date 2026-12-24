struct Slot { unsigned int id : 13; unsigned int rest : 19; };
extern char data_ov002_022cf08c[];
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern int func_ov002_02281494(int id, int flag);

int func_ov002_02281650(int a0, int player, int unused2) {
    int i;
    int result = 0;
    char *row = data_ov002_022cf08c + (player & 1) * 0x868;
    char *id_ptr = row + 0x30;
    for (i = 0; i <= 4; i++, row += 0x14, id_ptr += 0x14) {
        if (((*(unsigned int *)(row + 0x40) >> 8) & 1) != 0) {
            if (Ov002_EffectFitsSlot(a0, player, i) != 0) {
                if (func_ov002_02281494(((struct Slot *)id_ptr)->id, 0) != 0)
                    result++;
            }
        }
    }
    return result;
}

