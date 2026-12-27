typedef unsigned short u16;
typedef void (*Handler)(int player, int arg1, int arg2);

extern int Ov002_FindCardListHandlerIndex(u16 a);
extern char data_ov002_022cac38[];  /* raw byte table, stride 8, function ptr at offset 0 of each entry */
extern int data_ov002_022cdb98[];

int Ov002_CountListableCards(int player, int arg1, int arg2)
{
    int idx;
    int old_val;
    int new_val;

    idx = Ov002_FindCardListHandlerIndex((u16)arg1);
    old_val = data_ov002_022cdb98[0xc / 4];
    if (idx >= 0) {
        Handler fn = *(Handler *)(data_ov002_022cac38 + idx * 8);
        fn(player, arg1, arg2);
    }
    new_val = data_ov002_022cdb98[0xc / 4];
    data_ov002_022cdb98[0xc / 4] = old_val;
    return new_val - old_val;
}
