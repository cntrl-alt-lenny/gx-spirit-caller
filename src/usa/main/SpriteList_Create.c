/* SpriteList_Create: bit-test arg, conditionally post tasks 0xa4c and store handles. */

typedef struct {
    void *f_0;
    void *f_4;
} data_02103d6c_t;

extern data_02103d6c_t data_02103c8c;
extern void *Task_PostLocked(int a, int b, int c);
extern void SpriteList_Init(int x);

void SpriteList_Create(int flags) {
    if (flags & 0x1) {
        data_02103c8c.f_0 = Task_PostLocked(0xa4c, 4, 1);
        SpriteList_Init(1);
    }
    if (flags & 0x2) {
        data_02103c8c.f_4 = Task_PostLocked(0xa4c, 4, 1);
        SpriteList_Init(2);
    }
}
