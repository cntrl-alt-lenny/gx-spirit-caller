/* func_02033344: same shape as Layer_GetMappingOfEngine.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    func_02045744
 *     bl    func_020457d8
 *     ldmia sp!, {r3, pc}
 */

extern void func_02045744(void);
extern int func_020457d8(void);

/* Every caller passes the func_0203268c() object; it is not used here. */
int func_02033344(void *p) {
    func_02045744();
    return func_020457d8();
}
