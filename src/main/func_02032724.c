typedef struct {
    unsigned char pad[0xc80];
    void *entries;
} EntryList;

extern int func_02032e6c(void *ctx, int arg);

/* Release the entry array allocated by func_020326d4. */
void func_02032724(void *ctx)
{
    EntryList *list = (EntryList *)((unsigned char *)ctx + 0x1fc);
    void **slot = &list->entries;

    if (*slot == 0)
        return;

    func_02032e6c(ctx, (int)*slot);
    *slot = 0;
}
