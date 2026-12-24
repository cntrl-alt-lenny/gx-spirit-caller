/* WcmCpsifKACallback: thunk — `WcmCpsifUnlockMutexInIRQ(data_021a07bc)`. */

extern void WcmCpsifUnlockMutexInIRQ(void *p);
extern char data_021a07bc[];

void WcmCpsifKACallback(void) {
    WcmCpsifUnlockMutexInIRQ(data_021a07bc);
}
