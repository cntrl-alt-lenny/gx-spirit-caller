typedef struct {
    char pad0[0x168];
    unsigned int mask;
} Obj;

int Script_SetAnimationMask(Obj *object, int index, int on) {
    if (index < 0) {
        object->mask = on ? ~0u : 0;
    } else if (on) {
        object->mask |= 1 << index;
    } else {
        object->mask &= ~(1 << index);
    }
    return 1;
}
