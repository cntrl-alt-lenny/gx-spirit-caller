extern unsigned char *data_0219ee44;
extern volatile unsigned int data_0219ee48;
extern volatile unsigned int data_0219ee14;
extern volatile unsigned int data_0219ee1c;
extern unsigned char data_02101dd8[];
extern void func_02094688(void *src, void *dst, int n);

void put_in_buffer(void *a, void *b, unsigned char *packet, unsigned int size, void *extra,
    unsigned int extra_size) {
    unsigned short length;
    unsigned int next;

    if (data_0219ee44 == 0) {
        return;
    }
    if (data_0219ee48 == 0) {
        return;
    }
    if (size + extra_size < 8) {
        return;
    }
    if (size + extra_size > 0x5e4) {
        return;
    }
    if (packet[0] != data_02101dd8[0]) {
        return;
    }
    if (packet[1] != data_02101dd8[1]) {
        return;
    }
    if (packet[2] != data_02101dd8[2]) {
        return;
    }
    if (packet[6] != 8) {
        return;
    }
    if (packet[7] != 0 && packet[7] != 6) {
        return;
    }
    length = (size + extra_size + 9) & ~1;
    next = data_0219ee14 + length;
    if (data_0219ee14 < data_0219ee1c) {
        if (data_0219ee1c <= next) {
            return;
        }
    }
    if (next == data_0219ee48) {
        next = 0;
        if (data_0219ee1c == 0) {
            return;
        }
    } else if (next > data_0219ee48) {
        next = length;
        if (data_0219ee1c <= length) {
            return;
        }
    }
    if (data_0219ee14 + length > data_0219ee48) {
        if (data_0219ee48 - data_0219ee14 >= 2) {
            *(unsigned short *)(data_0219ee44 + data_0219ee14) = 0;
        }
        data_0219ee14 = 0;
    }
    *(unsigned short *)(data_0219ee44 + data_0219ee14) = length;
    func_02094688(b, data_0219ee44 + data_0219ee14 + 2, 6);
    func_02094688(a, data_0219ee44 + data_0219ee14 + 8, 6);
    func_02094688(packet + 6, data_0219ee44 + data_0219ee14 + 14, size - 6);
    if (extra != 0 && extra_size != 0) {
        func_02094688(extra, data_0219ee44 + data_0219ee14 + 8 + size, extra_size);
    }
    data_0219ee14 = next;
}
