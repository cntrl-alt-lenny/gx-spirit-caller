extern void *data_0219d8d8;
extern void *data_0219d8dc;
extern void *data_0219d8e0;
extern void *data_0219d8e4;
extern void *data_0219d8e8;

void *func_0203c8b0(int sel) {
    if (sel & 0x1) {
        return data_0219d8e8;
    }
    if (sel & 0x2) {
        return data_0219d8dc;
    }
    if (sel & 0x4) {
        return data_0219d8e0;
    }
    if (sel & 0x8) {
        return data_0219d8e4;
    }
    if (sel & 0x10) {
        return data_0219d8d8;
    }
    return 0;
}
