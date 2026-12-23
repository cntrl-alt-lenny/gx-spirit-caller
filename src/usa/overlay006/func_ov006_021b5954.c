struct State { int state; int timer; };
extern char data_ov006_0224f278[];
extern int data_ov006_0225df48[];
struct Context { int step; int flag; int handle; struct State pending; int choice; };
extern struct Context data_ov006_0224f26c;
extern int func_ov006_021b5a70(void);
extern int func_ov006_021b586c(void);
extern int func_ov006_021b5894(void);
extern int func_ov006_021c9df0(char *self);
extern int func_ov006_021ca294(int *base);
typedef enum { FALSE, TRUE } Bool;
static inline Bool active(int *base) { return *base != 0; }
int func_ov006_021b5954(void) {
    int *base = data_ov006_0225df48;
    struct State *state = (struct State *)data_ov006_0224f278;
    int done = 0;
    if (state->state != 0) {
        func_ov006_021b5a70();
    } else if (active(base)) {
        if (func_ov006_021c9df0((char *)base)) {
            int result = base[18];
            switch (base[19]) {
            case 0x18:
                if (result != 0) done = 1;
                else { state->state = 1; state->timer = 0; }
                break;
            case 0x19:
                state->state = 2;
                state->timer = data_ov006_0224f26c.choice != 0 ? 0x1a : 0x1c;
                break;
            case 0x1a:
            case 0x1b:
                done = 1;
                break;
            case 0x1c:
                if (result != 0) done = 1;
                else { state->state = 1; state->timer = 0; }
                break;
            }
            func_ov006_021ca294(base);
        }
    } else {
        done = 1;
    }
    func_ov006_021b586c();
    func_ov006_021b5894();
    if (done) data_ov006_0224f26c.step = 3;
    return done;
}
