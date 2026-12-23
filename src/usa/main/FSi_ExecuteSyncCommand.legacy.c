#include <nitro/fs_inner.h>

typedef struct {
    char _pad_0[0x8];
    int field_8;
    char _pad_c[0x4];
    int field_10;
    int field_14;
} Self_t;

extern int FSi_NextCommand(int a0);
extern void FSi_ExecuteAsyncCommand(void);

int FSi_ExecuteSyncCommand(Self_t *self) {
    int r;
    r = FSi_TranslateCommand(self, self->field_10);
    FSi_ReleaseCommand(self, r);
    if (FSi_NextCommand(self->field_8) != 0) {
        FSi_ExecuteAsyncCommand();
    }
    return self->field_14 == 0;
}
