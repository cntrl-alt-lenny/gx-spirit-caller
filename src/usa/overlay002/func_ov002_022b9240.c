/* func_ov002_022b9240: spin up the ccf74 task, kick it (id -1, arg 11264), free
 * the handle, return 1. */
#include "ov002_core.h"
extern char data_ov002_022ccf74[];
extern int File_Load(void *a, int b, int c);
extern int Texture_Load(int a, int b, int c);
extern void Task_Invoke(int a);
int func_ov002_022b9240(int unused0) {
    int h = File_Load(data_ov002_022ccf74, 4, 0);
    Texture_Load(h, -1, 11264);
    Task_Invoke(h);
    return 1;
}
