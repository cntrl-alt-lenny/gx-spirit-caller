/* func_02006b10: init a 0x48 stack record, run it against arg, return the
 * result and (if nonzero) finalize.
 *   FS_InitFile(&buf)
 *   r = FS_OpenFile(&buf, arg)
 *   if (r) FS_CloseFile(&buf)
 *   return r
 */

#include <nitro/fs.h>

int func_02006b10(void *arg) {
    char buf[0x48];
    int r;
    FS_InitFile(buf);
    r = FS_OpenFile(buf, arg);
    if (r != 0) {
        FS_CloseFile(buf);
    }
    return r;
}
