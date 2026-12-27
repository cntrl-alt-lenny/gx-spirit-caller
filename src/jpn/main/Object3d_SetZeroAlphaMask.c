/* A negative index changes all bits at once. */
struct Obj0200c74c {
    char _pad[0x78];
    unsigned int flags;   /* 0x78 */
};

int Object3d_SetZeroAlphaMask(struct Obj0200c74c *obj, int bit, int enabled) {
    if (bit < 0) {
        obj->flags = enabled ? (unsigned int)-1 : 0u;
    } else if (enabled) {
        obj->flags = obj->flags | (1u << bit);
    } else {
        obj->flags = obj->flags & ~(1u << bit);
    }
    return 1;
}
