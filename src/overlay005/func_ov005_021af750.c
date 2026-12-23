extern char *data_ov005_021b1abc[];
extern const unsigned char data_ov005_021b15b4[];

#define BE(p) ((((const unsigned char *)(p))[0] << 8) + ((const unsigned char *)(p))[1])

int func_ov005_021af750(char *p, int index)
{
    char **row = data_ov005_021b1abc;
    int count = 0;
    int code;
    int end;
    int result;

    while (row[index][count * 2] != 0) {
        p[count * 2 + 0x8c] = row[index][count * 2];
        p[count * 2 + 0x8d] = row[index][count * 2 + 1];
        count++;
    }
    code = BE(data_ov005_021b15b4 + index * 2);
    end = BE(data_ov005_021b15b4 + (index * 2 + 2));
    for (; code < end; code++) {
        int low = code & 0xff;
        if (low == 0x7f)
            continue;
        if (low < 0x40 || low >= 0xfd) {
            code += (unsigned char)(0x40 - low) - 1;
            continue;
        }
        p[count * 2 + 0x8c] = code >> 8;
        p[count * 2 + 0x8d] = low;
        count++;
    }
    result = count;
    for (; count < 0x1a0; count++) {
        p[count * 2 + 0x8c] = 0;
        p[count * 2 + 0x8d] = 0;
    }
    return result;
}
