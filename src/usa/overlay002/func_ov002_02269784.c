extern int func_ov002_02257bc0(void *arg0, int arg1);
extern void func_ov002_021b1490(int a, int b, void *c, int n);
typedef struct { unsigned short low:8; unsigned short high:8; } State;
typedef struct { unsigned short id; unsigned short unused; unsigned short done:1; unsigned short flags:15; char pad[18]; } Record;
extern struct { char pad[14]; State state; } data_ov002_022cdb88;
extern State data_ov002_022cdb96;
extern Record data_ov002_022ce4a8[];
extern struct {
    char pad[0x484]; int index; int unused; void *current;
    char pad2[0x128]; int a; int b;
} data_ov002_022ce1a8;
int func_ov002_02269784(void) {
    int index = data_ov002_022ce1a8.index;
    Record *current = &data_ov002_022ce4a8[index];
    Record *previous = index > 0 ? current - 1 : 0;
    if (previous && previous->id == 0) previous = 0;
    switch (data_ov002_022cdb88.state.low) {
    case 0: {
        unsigned short next = data_ov002_022cdb88.state.low + 1;
        data_ov002_022ce1a8.a = 0;
        data_ov002_022ce1a8.b = 0;
        data_ov002_022cdb88.state.low = next;
    }
    case 1: {
        int result;
        data_ov002_022ce1a8.current = current;
        result = func_ov002_02257bc0(current, (int)previous);
        if (result != 0) {
            unsigned short done = result > 0 ? 1 : 0;
            current->done = done;
            data_ov002_022cdb96.low++;
        }
        return 0;
    }
    case 2:
        func_ov002_021b1490(0x1b, -1, current, 0x18);
        return 1;
    }
    return 1;
}
