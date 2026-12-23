extern int func_ov002_02257b6c(void *arg0, int arg1);
extern void func_ov002_021b1490(int a, int b, void *c, int n);
typedef struct { unsigned short low:8; unsigned short high:8; } State;
typedef struct { unsigned short id; unsigned short flags:15; unsigned short done:1; char pad[20]; } Record;
extern struct { char pad[12]; State state; } data_ov002_022cdb88;
extern State data_ov002_022cdb94;
extern Record data_ov002_022ce4a8[];
extern struct {
    char pad[0x484]; int index; int unused; void *current;
    char pad2[0x124]; int a; int b; int c;
} data_ov002_022ce1a8;
int func_ov002_02269668(void) {
    int index = data_ov002_022ce1a8.index;
    Record *current = &data_ov002_022ce4a8[index];
    Record *previous = index > 0 ? current - 1 : 0;
    switch (data_ov002_022cdb88.state.high) {
    case 0: {
        unsigned short next = data_ov002_022cdb88.state.high + 1;
        data_ov002_022ce1a8.a = 0;
        data_ov002_022ce1a8.c = 0;
        data_ov002_022cdb88.state.high = next;
    }
    case 1: {
        int result;
        data_ov002_022ce1a8.current = current;
        result = func_ov002_02257b6c(current, (int)previous);
        if (result != 0) {
            unsigned short done = result > 0 ? 1 : 0;
            current->done = done;
            data_ov002_022cdb94.high++;
        }
        return 0;
    }
    case 2:
        func_ov002_021b1490(0x1d, -1, current, 0x18);
        return 1;
    }
    return 1;
}

