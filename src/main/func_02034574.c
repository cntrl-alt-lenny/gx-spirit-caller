/* func_02034574: C-42 — 7-helper void thunk.
 *
 *   push {r3, lr}
 *   bl func_0203268c; bl func_020331b0; bl PacketQueue_GetCurrent; bl PacketQueue_Free
 *   bl func_02031eac; bl func_020320c8; mov r0, #0; bl func_02034174; pop
 */

extern void *func_0203268c(void);
extern void func_020331b0(void *);
extern void *PacketQueue_GetCurrent(void);
extern void PacketQueue_Free(void *);
extern void *func_02031eac(void);
extern void func_020320c8(void *);
extern void func_02034174(int x);

void func_02034574(void) {
    func_020331b0(func_0203268c());
    PacketQueue_Free(PacketQueue_GetCurrent());
    func_020320c8(func_02031eac());
    func_02034174(0);
}
