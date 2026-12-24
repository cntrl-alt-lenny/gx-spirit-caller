/* func_ov002_0229d01c: the ov006/ov002 "command-record" family (see
 * ov006_core.h's GraphicsLoad_Run note and the already-shipped sibling
 * func_ov002_0229d820) -- alloc a handle, fill+submit a 40-byte stack
 * command record, then Task_Invoke the handle. This member computes its
 * own handle via Card_LoadSmallPicture(c) (not the table-based File_Load),
 * and returns the record's +0xc value (b<<10 + 0x12800).
 */
extern int Card_LoadSmallPicture(int c);
extern int GraphicsLoad_Init(void *buf);
extern int GraphicsLoad_Run(void *buf);
extern void Task_Invoke(int handle);

int func_ov002_0229d01c(void *unused, int b, int c) {
    char local[40];
    int handle = Card_LoadSmallPicture(c);
    int result;

    GraphicsLoad_Init(local);
    {
        unsigned short flags = *(unsigned short *)(local + 0x14);
        result = (b << 10) + 0x12800;
        flags = (flags & ~0xf) | 9;
        *(unsigned short *)(local + 0x14) = flags;
    }
    *(int *)(local + 0) = handle;
    {
        unsigned short flags2 = *(unsigned short *)(local + 0x14);
        flags2 |= 0x10;
        *(int *)(local + 0xc) = result;
        *(unsigned short *)(local + 0x14) = flags2;
        *(unsigned short *)(local + 0x10) = (c != 0) ? -1 : 0;
    }
    GraphicsLoad_Run(local);
    Task_Invoke(handle);
    return result;
}
