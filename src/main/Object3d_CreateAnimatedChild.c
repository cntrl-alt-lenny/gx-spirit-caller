extern void *Object3d_CreateChild(void *model, void *parent);
extern void *Object3d_Activate(void *);

void *Object3d_CreateAnimatedChild(void *model, void *parent, void *arg2, int mode) {
    void *object = Object3d_CreateChild(model, parent);
    void *p;

    if (object == 0) {
        return 0;
    }
    if (mode != 1) {
        return object;
    }
    p = Object3d_Activate(object);
    if (p != 0 && arg2 != 0) {
        *(void **)((char *)p + 0x98) = arg2;
        *(int *)((char *)p + 0x9c) = mode;
    }
    return p;
}
