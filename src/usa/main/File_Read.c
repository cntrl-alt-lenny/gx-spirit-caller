#include <nitro/fs.h>
#include "../game/file_system.h"

extern int OS_IsThreadAvailable(void);
extern unsigned int Os_IsTickInitialised(void);
extern unsigned int OS_IsAlarmAvailable(void);
extern int File_ReadInTimedChunks(int *pos, void *buf, int len, int wait);

int File_Read(FsFile *file, void *dst, int length) {
    int pos;
    int wrap;
    int n;
    int flag = 1;

    if (!OS_IsThreadAvailable() || !Os_IsTickInitialised() || !OS_IsAlarmAvailable()) {
        flag = 0;
    }

    pos = file->open.file.position;
    wrap = pos & 0x1ff;
    if (wrap != 0) {
        wrap = 0x200 - wrap;
        if (length <= wrap) {
            return File_ReadInTimedChunks(&pos, dst, length, flag);
        }
        n = File_ReadInTimedChunks(&pos, dst, wrap, flag);
        if (wrap != n) {
            return wrap;
        }
        pos = pos + wrap;
        dst = (char *)dst + wrap;
        length = length - wrap;
    }
    return wrap + File_ReadInTimedChunks(&pos, dst, length, flag);
}
