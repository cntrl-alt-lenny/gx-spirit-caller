/* Read through one label and clear through the alias to keep two address literals. */

extern void *gScriptLightPool;
extern void *data_0219a8e4_alias;
extern void Task_InvokeLocked(void *p);

int Script_FreeLightPool(void) {
    void * volatile *test_p  = (void * volatile *)&gScriptLightPool;
    void * volatile *store_p = (void * volatile *)&data_0219a8e4_alias;
    if (*test_p != 0) {
        Task_InvokeLocked(*store_p);
        *store_p = 0;
    }
    return 1;
}
