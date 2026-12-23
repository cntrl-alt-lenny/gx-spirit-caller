/* func_ov006_021b55d8: family c70c4c3a — run four void sub-inits, set a
 * global state word to 5, return 1.
 */

extern void func_02001b84(void);
extern void func_0202c158(void);
extern void func_0202aeec(void);
extern void func_020068fc(void);
extern char data_ov006_0224f26c[];

int func_ov006_021b55d8(void) {
    func_02001b84();
    func_0202c158();
    func_0202aeec();
    func_020068fc();
    *(int *)data_ov006_0224f26c = 5;
    return 1;
}
