/* WcmCpsifKACallback: thunk — `WcmCpsifUnlockMutexInIRQ(data_021a089c)`. */

extern int WcmCpsifUnlockMutexInIRQ(void *p);
extern char data_021a089c[];

int WcmCpsifKACallback(void) {
    return WcmCpsifUnlockMutexInIRQ(data_021a089c);
}
