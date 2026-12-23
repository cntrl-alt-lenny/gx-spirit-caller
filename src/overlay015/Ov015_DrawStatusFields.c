/* Ov015_DrawStatusFields: redraw both status fields — for each of the two cached
 * strings, open a temp render onto its window with the field's value, blit it,
 * and free the temp. (ov015) */
#include <nnsys/g2d_load.h>

extern int  func_0201edac(int *, int);
extern void Task_Invoke(int);
extern int  func_0201ede4(int *, int);
extern char data_ov015_021b5ba0[];
extern char data_ov015_021b5e04[];
extern char data_ov015_021b5df0[];
void Ov015_DrawStatusFields(void *o, int valA, int valB) {
    int slotA, slotB;
    int hA = func_0201edac(&slotA, *(int *)(data_ov015_021b5ba0 + 0x0));
    NNS_G2dLoadImage1DMapping(slotA, valA, o, data_ov015_021b5e04);
    Task_Invoke(hA);
    {
        int hB = func_0201ede4(&slotB, *(int *)(data_ov015_021b5ba0 + 0x4));
        NNS_G2dLoadPalette(slotB, valB, o, data_ov015_021b5df0);
        Task_Invoke(hB);
    }
}
