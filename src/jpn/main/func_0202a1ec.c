/* Read through one label and clear through the alias to keep two address literals. */

extern void *gScriptEffectPool;
extern void *data_0219a934_alias;   /* SAME address — see symbols.txt */
extern void Task_InvokeLocked(void *p);
extern void Script_ResetDisplayEffects(void);

int Script_FreeEffectPool(void) {
    void * volatile *test_p  = (void * volatile *)&gScriptEffectPool;
    void * volatile *store_p = (void * volatile *)&data_0219a934_alias;
    if (*test_p != 0) {
        Task_InvokeLocked(*store_p);
        *store_p = 0;
    }
    Script_ResetDisplayEffects();
    return 1;
}
