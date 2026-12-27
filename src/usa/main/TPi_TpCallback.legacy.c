typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    u16 x, y, touch, valid;
} Sample;

typedef union {
    struct {
        unsigned x : 12;
        unsigned y : 12;
        unsigned touch : 1;
        unsigned valid : 2;
        unsigned pad : 5;
    } b;
    u16 h[2];
} Raw;

typedef struct {
    void (*callback)(int, int, int);
    Sample sample;
    u16 index;
    u16 mode;
    Sample *samples;
    u16 length;
    char pad[0x1a];
    u16 enabled, status, flags, active;
} State;

extern State data_021a82b4;
extern void func_02093b08(void);

void TPi_TpCallback(int unused, unsigned int value, int error) {
    u16 command = (u16)value;
    u16 op = (command & 0x7f00) >> 8;
    u16 result;

    if (error) {
        data_021a82b4.flags |= 1 << op;
        if (data_021a82b4.callback) {
            data_021a82b4.callback(op, 4, 0);
        }
        return;
    }
    if (op == 16) {
        Raw raw;
        Sample *sample;

        data_021a82b4.index++;
        if (data_021a82b4.index >= data_021a82b4.length) {
            data_021a82b4.index = 0;
        }
        sample = &data_021a82b4.samples[data_021a82b4.index];
        raw.h[0] = *(u16 *)0x027fffaa;
        raw.h[1] = *(u16 *)0x027fffac;
        sample->x = raw.b.x;
        sample->y = raw.b.y;
        sample->touch = (u8)raw.b.touch;
        sample->valid = (u8)raw.b.valid;
        if (data_021a82b4.callback) {
            data_021a82b4.callback(op, 0, (u8)data_021a82b4.index);
        }
        return;
    }
    if (!(value & 0x1000000)) {
        return;
    }
    switch (command & 0xff) {
    case 0:
        switch (op) {
            case 0: {
                Raw raw;

                raw.h[0] = *(u16 *)0x027fffaa;
                raw.h[1] = *(u16 *)0x027fffac;
                data_021a82b4.status = 0;
                data_021a82b4.sample.x = raw.b.x;
                data_021a82b4.sample.y = raw.b.y;
                data_021a82b4.sample.touch = (u8)raw.b.touch;
                data_021a82b4.sample.valid = (u8)raw.b.valid;
                break;
            }
        case 1:
            data_021a82b4.status = 2;
            break;
        case 2:
            data_021a82b4.status = 0;
            break;
        }
        data_021a82b4.active &= ~(1 << op);
        if (data_021a82b4.callback) {
            data_021a82b4.callback(op, 0, 0);
        }
        return;
    case 4:
        result = 3;
        goto report_error;
    case 2:
        result = 1;
        goto report_error;
    case 3:
        result = 2;
        report_error: {
            void (*callback)(int, int, int);
            u16 active;

            data_021a82b4.flags |= 1 << op;
            u16 *masks = (u16 *)&data_021a82b4;

            active = masks[27];
            active &= ~(1 << op);
            callback = data_021a82b4.callback;
            masks[27] = active;
            if (callback) {
                callback(op, (u8)result, 0);
            }
        }
        break;
    default:
        func_02093b08();
        break;
    }
}
