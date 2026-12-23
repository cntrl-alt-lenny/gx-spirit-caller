/* Draws cell data_ov011_021d4030[id]. A tag other than -1 first selects that frame;
 * -1 keeps the current one and steps the animation afterwards (cells 1 and 2 stay still). */
extern void *data_ov011_021d4030[];
extern void func_0201e7ac(void *cell, int unused1);
extern void func_0201e798(void *cell, int value);
extern int NNS_G2dTickCellAnimation(void *cell, int unused1);
extern void *func_0201ea4c(int which, void *cell, int *offset, int index, int mode, int matrix, int slot,
                           int priority, int tile, int palette, int objmode, int mosaic);

void func_ov011_021cc0d0(int id, int tag, int priority, int slot, int *offset, int objmode, int index, int matrix) {
    void *cell = data_ov011_021d4030[id];

    if (tag != -1) func_0201e7ac(cell, (unsigned short)tag);
    func_0201ea4c(1, cell, offset, (unsigned short)index, 0, matrix, slot, priority, 0, 0, objmode, 0);
    if (tag != -1) return;
    func_0201e798(cell, 1);
    switch (id) {
    case 1:
    case 2:
        return;
    }
    NNS_G2dTickCellAnimation(cell, 0x1000);
}
