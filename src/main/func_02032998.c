/* func_02032998: take over the entry with the given index, then tell the callback.
 *
 * The block starts at 0xdfc of the context: the compiler splits an address this large into +0x1fc
 * and +0xc00 and adds the member's own offset to the second part. func_02032724 is the same. */
typedef struct {
    int words[3];
} Entry;

typedef struct {
    char pad0[0x40];
    char profile[0x40];
    Entry *entries;
    char pad84[0x50];
} Block;

typedef struct {
    char pad0[0xdfc];
    Block block;
    void (*callback)(void *arg, int index);
} Context;

extern void func_02052c58(void *profile, void *entry);

void func_02032998(void *arg, int index, Context *context) {
    Block *block = &context->block;

    func_02052c58(block->profile, &block->entries[index]);
    if (context->callback == 0) return;
    context->callback(arg, index);
}
