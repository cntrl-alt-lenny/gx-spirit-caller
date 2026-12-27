/* A negative index changes all bits at once. */
struct Obj0200c65c {
    char _pad[0x6c];
    unsigned int flags;
};

int Object3d_SetNodeVisibilityMask(struct Obj0200c65c *obj, int bit, int enabled) {
    if (bit < 0) {
        obj->flags = enabled ? (unsigned int)-1 : 0u;
    } else if (enabled) {
        obj->flags = obj->flags | (1u << bit);
    } else {
        obj->flags = obj->flags & ~(1u << bit);
    }
    return 1;
}
