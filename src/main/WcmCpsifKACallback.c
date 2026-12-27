extern void WcmCpsifUnlockMutexInIRQ(void *mutex);
extern char data_021a089c[];

void WcmCpsifKACallback(void) {
    WcmCpsifUnlockMutexInIRQ(data_021a089c);
}
