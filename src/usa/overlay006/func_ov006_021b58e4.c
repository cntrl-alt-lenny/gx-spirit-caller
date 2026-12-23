extern int func_ov006_021b5604(int);
/* This caller passes a pointer although the callee's C definition takes void. */
extern int func_ov006_021c9dc8(void *);
extern char data_ov006_0225df48[];
struct State { int state; int timer; };
extern char data_ov006_0224f278[];
extern int data_ov006_0224f26c;
int func_ov006_021b58e4(void) {
    struct State *state = (struct State *)data_ov006_0224f278;
    func_ov006_021b5604(1);
    func_ov006_021c9dc8(data_ov006_0225df48);
    state->state = 2;
    state->timer = 0x18;
    data_ov006_0224f26c = 4;
    return 1;
}
