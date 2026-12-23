/* WcmCpsifTryLockMutexInIRQ: take a reference on o for OS_IrqHandler: claim an unowned
 * slot (f8) for it, or add a reference when it already owns it; 1 on
 * success, 0 when another owner holds the slot. */
typedef struct {
    unsigned char _pad_00[8];
    void (*owner)(void);
    int refs;
} Obj;
extern void OS_IrqHandler(void);

int WcmCpsifTryLockMutexInIRQ(Obj *o) {
    if (o->owner == 0) {
        o->owner = OS_IrqHandler;
        o->refs++;
        return 1;
    }
    if (o->owner == OS_IrqHandler) {
        o->refs++;
        return 1;
    }
    return 0;
}
