#include <nitro/fs_inner.h>

typedef struct {
    char _pad_0[0x8];
    int field_8;
    char _pad_c[0x4];
    int field_10;
    int field_14;
} Self_t;

extern void *FSi_NextCommand(int self);
extern void FSi_ExecuteAsyncCommand(void *self);

int FSi_ExecuteSyncCommand(Self_t *self) {
    int r;
    void *next;
    r = FSi_TranslateCommand(self, self->field_10);
    FSi_ReleaseCommand(self, r);
    next = FSi_NextCommand(self->field_8);
    if (next != 0) {
        FSi_ExecuteAsyncCommand(next);
    }
    return self->field_14 == 0;
}
