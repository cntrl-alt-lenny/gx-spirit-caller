/* WcmCpsifKACallback: thunk — `WcmCpsifUnlockMutexInIRQ(data_021a07bc)`. */

extern int WcmCpsifUnlockMutexInIRQ(void *p);
extern char data_021a07bc[];

int WcmCpsifKACallback(void) {
    return WcmCpsifUnlockMutexInIRQ(data_021a07bc);
}
