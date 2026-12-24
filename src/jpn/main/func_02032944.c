/* The block starts at 0xdf4 of the context: the compiler splits an address this large into +0x1f4
 * and +0xc00 and adds the member's own offset to the second part. func_020326d0 is the same.
 */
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
    char pad0[0xdf4];
    Block block;
    void (*callback)(void *arg, int index);
} Context;

extern int func_02052be4(void *profile, void *entry);

void func_02032944(void *arg, int index, Context *context) {
    Block *block = &context->block;

    func_02052be4(block->profile, &block->entries[index]);
    if (context->callback == 0) return;
    context->callback(arg, index);
}
