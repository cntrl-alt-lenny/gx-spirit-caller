/* push {r3, lr}
 *   bl func_02032638; bl func_0203315c; bl PacketQueue_GetCurrent; bl PacketQueue_Free
 *   bl func_02031e58; bl func_02032074; mov r0, #0; bl func_02034124; pop
 */

extern void *func_02032638(void);
extern void func_0203315c(void *);
extern void *PacketQueue_GetCurrent(void);
extern void PacketQueue_Free(void *);
extern void *func_02031e58(void);
extern void func_02032074(void *);
extern void func_02034124(int x);

void func_02034524(void) {
    func_0203315c(func_02032638());
    PacketQueue_Free(PacketQueue_GetCurrent());
    func_02032074(func_02031e58());
    func_02034124(0);
}
