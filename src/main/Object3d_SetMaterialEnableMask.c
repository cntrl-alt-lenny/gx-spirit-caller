/* A negative index changes all bits at once. */
struct Obj0200c6ac {
    char _pad[0x70];
    unsigned int flags;
};

int Object3d_SetMaterialEnableMask(struct Obj0200c6ac *obj, int bit, int enabled) {
    if (bit < 0) {
        obj->flags = enabled ? (unsigned int)-1 : 0u;
    } else if (enabled) {
        obj->flags = obj->flags | (1u << bit);
    } else {
        obj->flags = obj->flags & ~(1u << bit);
    }
    return 1;
}
