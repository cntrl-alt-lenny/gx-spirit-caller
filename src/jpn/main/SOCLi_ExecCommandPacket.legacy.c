/* SOCLi_ExecCommandPacket: if p->field_d == 1, build a struct via OS_InitMessageQueue,
 * stash it at p->field_8, run SOCLi_SendCommandPacket, then look the result up via
 * OS_ReceiveMessage's out-param. Otherwise clear p->field_8 and return
 * SOCLi_SendCommandPacket's result directly.
 */

extern int SOCLi_SendCommandPacket(void *self, void *p);
extern void OS_InitMessageQueue(void *out1, int a1, int a2);
extern int OS_ReceiveMessage(void *in1, int *out, int flag);

int SOCLi_ExecCommandPacket(void *self, char *p) {
    int local8[9];
    int result;
    int local4;

    if (*(signed char *)(p + 0xd) == 1) {
        OS_InitMessageQueue(local8, (int)&local4, 1);
        *(void **)(p + 0x8) = local8;
        SOCLi_SendCommandPacket(self, p);
        OS_ReceiveMessage(local8, &result, 1);
    } else {
        *(void **)(p + 0x8) = 0;
        result = SOCLi_SendCommandPacket(self, p);
    }
    return result;
}
