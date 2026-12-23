extern void *data_021a63c8;
extern void OS_DisableScheduler(void *param0);
extern void OSi_UnlockAllMutex(void *param0);
extern void OSi_RemoveSpecifiedLinkFromQueue(void *param0, void *param1);
extern void OSi_RemoveThreadFromList(void *param0);
extern void OS_WakeupThread(void *param0);
extern void OS_EnableScheduler(void);
extern void OS_RescheduleThread(void);
extern void func_02093bfc(void);

void OSi_ExitThread_Destroy(void) {
    void *p0 = data_021a63c8;
    void *r4 = *(void **)p0;
    OS_DisableScheduler(p0);
    OSi_UnlockAllMutex(r4);
    {
        void *field78 = *(void **)((char *)r4 + 0x78);
        if (field78 != 0) {
            OSi_RemoveSpecifiedLinkFromQueue(field78, r4);
        }
    }
    OSi_RemoveThreadFromList(r4);
    *(int *)((char *)r4 + 0x64) = 2;
    OS_WakeupThread((char *)r4 + 0x9c);
    OS_EnableScheduler();
    OS_RescheduleThread();
    func_02093bfc();
}
