struct Instruction {
    int op, a, b;
};

struct OverlayState {
    unsigned char pad[0xfa0];
    struct Instruction *code;
    int sp, pc;
    unsigned char pad2[0x20];
    unsigned :24;
    unsigned delay:8;
};

struct OverlayWork {
    int stack[2000];
    unsigned char pad[0x18];
    int sp, pc;
    unsigned char pad2[0x14];
    unsigned flags;
    unsigned char pad3[8];
    unsigned :24;
    unsigned delay:8;
};

struct Command {
    char name[256];
    int argc;
};

struct ArgCount {
    int argc;
    char pad[256];
};

extern struct OverlayState data_ov000_021c8c40;
extern struct OverlayWork data_ov000_021c7c8c;
extern int data_ov000_021c9bcc[];
extern int (*data_ov000_021b68ec[])(int *);
extern struct ArgCount data_ov000_021b6ac4[];
extern struct Command data_ov000_021b69c4[];
extern int func_020b3870(int, int);

void func_ov000_021b1444(void) {
    struct Instruction *code = data_ov000_021c8c40.code;
    int sp = data_ov000_021c8c40.sp;
    int pc = data_ov000_021c8c40.pc;
    int *lhs;
    unsigned *flags;
    struct OverlayWork *work = &data_ov000_021c7c8c;
    int *stack = work->stack;
    int *base = data_ov000_021c9bcc;
    struct Instruction ins;

    if (data_ov000_021c8c40.delay) {
        work->delay--;
        return;
    }
    flags = &work->flags;
    do {
        ins = code[pc++];
        switch (ins.op) {
        case 0:
            stack[sp++] = ins.a;
            break;
        case 2:
            stack[sp++] = stack[ins.b + base[ins.a]];
            break;
        case 3:
            stack[ins.b + base[ins.a]] = stack[--sp];
            break;
        case 4: {
            int level = ins.a + 1;
            stack[sp] = base[level];
            stack[sp + 1] = pc;
            base[level] = sp;
            pc = ins.b;
            break;
        }
        case 5:
            if (data_ov000_021b68ec[ins.b]) {
                if (data_ov000_021b68ec[ins.b](&stack[sp - data_ov000_021b6ac4[ins.b].argc]))
                    sp -= data_ov000_021b6ac4[ins.b].argc;
                else
                    pc--;
                goto done;
            }
            break;
        case 6:
            if (data_ov000_021b68ec[ins.b]) {
                int result = data_ov000_021b68ec[ins.b](&stack[sp - data_ov000_021b69c4[ins.b].argc]);
                sp -= data_ov000_021b69c4[ins.b].argc;
                stack[sp++] = result;
            } else {
                stack[sp++] = 0;
            }
            break;
        case 7: {
            int result = stack[sp - 1];
            sp = base[ins.a];
            base[ins.a] = stack[sp];
            pc = stack[sp + 1];
            sp -= ins.b;
            stack[sp++] = result;
            if (!pc)
                *flags |= 0x80000;
            break;
        }
        case 8:
            sp += ins.a;
            break;
        case 9:
            pc = ins.a;
            break;
        case 10:
            if (!stack[--sp])
                pc = ins.a;
            break;
        case 1:
            switch (ins.a) {
            case 0:
                stack[sp - 1] = -stack[sp - 1];
                break;
            case 1:
                sp--;
                stack[sp - 1] += stack[sp];
                break;
            case 2:
                sp--;
                stack[sp - 1] -= stack[sp];
                break;
            case 3:
                sp--;
                stack[sp - 1] *= stack[sp];
                break;
            case 4: {
                sp--;
                lhs = &stack[sp];
                lhs[-1] = func_020b3870(lhs[-1], stack[sp]);
                break;
            }
            case 5:
                stack[sp - 1] &= 1;
                break;
            case 6:
                sp--;
                stack[sp - 1] = stack[sp - 1] == stack[sp];
                break;
            case 7:
                sp--;
                stack[sp - 1] = stack[sp - 1] < stack[sp];
                break;
            case 8:
                sp--;
                stack[sp - 1] = stack[sp - 1] > stack[sp];
                break;
            case 9:
                sp--;
                stack[sp - 1] = stack[sp - 1] != stack[sp];
                break;
            case 10:
                sp--;
                stack[sp - 1] = stack[sp - 1] <= stack[sp];
                break;
            case 11:
                sp--;
                stack[sp - 1] = stack[sp - 1] >= stack[sp];
                break;
            case 12:
            case 13:
                break;
            case 14:
                goto done;
            case 15:
                sp--;
                goto done;
            case 16:
                sp--;
                break;
            default:
                goto done;
            }
            break;
        }
    } while (pc);
done:
    work->sp = sp;
    work->pc = pc;
}
