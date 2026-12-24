/* func_ov002_022b3784: stash idx/val/mode into self's fields, launch
 * a File_Load task (via GraphicsLoad_Init/GraphicsLoad_Run setup) unless
 * mode==5, then dispatch on self->f58 to Sound_PlayEffect with a per-case
 * constant pair.
 */

typedef signed long s32;

extern int data_ov002_022ccb8c;
extern int data_ov002_022ccba8;
extern int File_Load(int *data, int a, int b);
extern int GraphicsLoad_Init(void *out);
extern int GraphicsLoad_Run(void *in);
extern void Task_Invoke(int task);
extern int Sound_PlayEffect(int a, int b, int c, int d);

void func_ov002_022b3784(char *self, s32 idx, int val, int mode) {
    char *p;
    char local[0x28];

    if (val == 0) return;

    p = self + idx * 4;
    *(int *)(p + 0x4c) = val;
    *(int *)(self + 0x58) = mode;
    *(int *)(self + 0x54) = 0x100;

    if (mode != 4) *(int *)(p + 0x44) = val;

    if (mode != 5) {
        int task;
        unsigned short v;
        int *dataPtr;

        if (mode == 0) dataPtr = &data_ov002_022ccb8c;
        else dataPtr = &data_ov002_022ccba8;
        task = File_Load(dataPtr, 4, 0);

        GraphicsLoad_Init(local);
        v = *(unsigned short *)(local + 0x14);
        v = (v & ~0xf) | 4;
        *(int *)(local + 0) = task;
        *(unsigned short *)(local + 0x14) = v;
        *(int *)(local + 0xc) = 0x4780;
        *(unsigned short *)(local + 0x10) = 0;
        GraphicsLoad_Run(local);
        Task_Invoke(task);
    }

    switch (*(int *)(self + 0x58)) {
    case 1:
    case 2: {
        int a = 0x39;
        int b = a - 0x3a;
        Sound_PlayEffect(a, b, 0, 1);
        return;
    }
    case 3: {
        int a = 0x4b;
        int b = a - 0x4c;
        Sound_PlayEffect(a, b, 0, 1);
        return;
    }
    case 0: {
        int a = 0x40;
        int b = a - 0x41;
        Sound_PlayEffect(a, b, 0, 1);
        break;
    }
    default:
        break;
    }
}
