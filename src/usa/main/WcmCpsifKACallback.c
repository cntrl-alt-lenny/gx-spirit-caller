extern void WcmCpsifUnlockMutexInIRQ(void *mutex);
extern char data_021a07bc[];

void WcmCpsifKACallback(void) {
    WcmCpsifUnlockMutexInIRQ(data_021a07bc);
}
