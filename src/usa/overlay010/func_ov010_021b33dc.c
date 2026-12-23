/* func_ov010_021b33dc: same shape as Ov018_LoadSpriteGraphics -- build two
 * sprite handles via func_0201ed58 / func_0201ed90, blit each through
 * NNS_G2dLoadImage1DMapping / NNS_G2dLoadPalette, then invoke both tasks.
 */

#include <nnsys/g2d_load.h>

extern int func_0201ed58(int *out, int cfg);
extern int func_0201ed90(int *out, int cfg);
extern void Task_Invoke(int h);
extern int data_ov010_021b8960[2];
extern char data_ov010_021b8be4[];
extern char data_ov010_021b8bd0[];

void func_ov010_021b33dc(int a0, int a1, int a2) {
    int s1;
    int s0;
    int h1;
    int h2;
    h1 = func_0201ed58(&s1, data_ov010_021b8960[0]);
    NNS_G2dLoadImage1DMapping(s1, a1, a0, data_ov010_021b8be4);
    Task_Invoke(h1);
    h2 = func_0201ed90(&s0, data_ov010_021b8960[1]);
    NNS_G2dLoadPalette(s0, a2, a0, data_ov010_021b8bd0);
    Task_Invoke(h2);
}
