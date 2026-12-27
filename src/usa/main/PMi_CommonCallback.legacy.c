typedef unsigned short u16;
typedef struct {
    u16 ready;
    u16 *out;
} Result;

typedef struct {
    int field_0;
    void (*field_4)(int, int);
    int field_8;
    unsigned int *field_c;
} State;

extern Result data_021a832c[5];
extern int data_021a82f0;
extern int data_021a82f4;
extern State data_021a8304;
extern void PMi_CallCallbackAndUnlock(int result);

void PMi_CommonCallback(int unused, unsigned int word, int error) {
    u16 command;
    u16 value;

    if (error != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }
    command = (word & 0x7f00) >> 8;
    value = word & 0xff;
    if (command >= 0x70 && command <= 0x74) {
        int index = command - 0x70;

        value = (u16)(value & 0xff);
        if (data_021a832c[index].out != 0) {
            *data_021a832c[index].out = value;
        }
        data_021a832c[index].ready = 1;
        value = 0;
    } else if (command == 0x60) {
        data_021a82f0 = 1;
    } else if (command == 0x62) {
        data_021a82f4 = 1;
    } else if (command == 0x67) {
        if (data_021a8304.field_c != 0) {
            *data_021a8304.field_c = value;
        }
        value = 0;
    }
    PMi_CallCallbackAndUnlock(value);
}
