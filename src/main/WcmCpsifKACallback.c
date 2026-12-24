/* WcmCpsifKACallback: thunk — `WcmCpsifUnlockMutexInIRQ(data_021a089c)`. */

extern void WcmCpsifUnlockMutexInIRQ(void *p);
extern char data_021a089c[];

void WcmCpsifKACallback(void) {
    WcmCpsifUnlockMutexInIRQ(data_021a089c);
}
