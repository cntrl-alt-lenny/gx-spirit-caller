typedef struct {
    char pad[0x80];
    int f80;
    unsigned int on : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int f5 : 1;
    unsigned int val : 16;
    unsigned int rest : 10;
} Obj_0200f044;

int Object3d_SetNodeAnimationMode(Obj_0200f044 *object, int mode, unsigned int val, int flag) {
    if (object != 0 && object->f80 != 0) {
        object->on = 1;
        object->f5 = flag;
        switch (mode) {
        case 0:
            val = 0;
        case 6:
            object->val = val;
        case 5:
            object->b1 = 0;
            object->b2 = 0;
            object->b3 = 0;
            object->b4 = 0;
            break;
        case 1:
            object->b1 = 1;
            object->b2 = 0;
            object->b4 = 0;
            break;
        case 2:
            object->b2 = 1;
            object->b1 = 0;
            object->b3 = 0;
            break;
        case 3:
            object->b3 = 1;
            object->b2 = 0;
            break;
        case 4:
            object->b4 = 1;
            object->b1 = 0;
            break;
        }
        return 1;
    }
    return 0;
}
