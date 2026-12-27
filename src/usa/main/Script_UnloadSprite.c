typedef struct {
    char pad0[0x184];
    short h184;
    char pad186[2];
    void *w188;
    char pad18c[0x19a - 0x18c];
    unsigned short h19a;
} Obj;

extern int Script_FreeMotionSlot(int index);
extern void Task_InvokeLocked(void *block);

int Script_UnloadSprite(Obj *object) {
    unsigned char *fp = (unsigned char *)object + 0x87;
    unsigned char *fq = fp + 0x100;
    if (object->h184 >= 0) {
        Script_FreeMotionSlot(object->h184);
        object->h184 = -1;
        *fq &= ~1;
    }
    if (object->w188 != 0) {
        Task_InvokeLocked(object->w188);
        object->w188 = 0;
    }
    object->h19a &= ~1;
    return 1;
}
