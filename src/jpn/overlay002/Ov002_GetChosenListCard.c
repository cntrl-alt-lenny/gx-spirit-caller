/* Ov002_GetChosenListCard: return data_ov002_022cdba8 + 4 * data_ov002_022cdb98[2]. */

extern int data_ov002_022cdb98[];
extern int data_ov002_022cdba8[];

int *Ov002_GetChosenListCard(void) {
    return &data_ov002_022cdba8[data_ov002_022cdb98[2]];
}
