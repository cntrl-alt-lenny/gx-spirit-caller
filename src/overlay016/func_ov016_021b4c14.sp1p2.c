/* Handles one key of the friend code entry screen: back, cursor left and right,
 * enter, clear, or a digit. Enter reads the twelve digits as a decimal number,
 * refuses an incomplete, own, invalid or known code, and otherwise stores the
 * friend in the first free record. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define DISPCNT (*(volatile u32 *)0x04000000)
#define DISPCNT_SUB (*(volatile u32 *)0x04001000)

#define CODE_DIGITS 12
#define NO_DIGIT 0xf
#define RECORD_COUNT 60

enum { KEY_BACK, KEY_LEFT, KEY_RIGHT, KEY_ENTER, KEY_CLEAR, KEY_DIGIT_0 };

/* Codes hold one decimal digit in four bits; the first four are in the high word. */
typedef struct {
    int state;
    u32 ownLow, ownHigh;
    u32 low, high;
    int position;       /* the digit under the cursor */
    int column, row;    /* the selected key */
    int done;
} CodeInput;

typedef struct { int mode, state, active, hit, unk10, height, y, step; } Dialog;

typedef struct {
    char pad0[0x24];
    int f_24;
} state_02053544_t;

typedef struct {
    char friendData[12];
    int id;
    unsigned char flag;
    char code[55];      /* the code as text */
    int used;
    char pad4c[8];
} Record;

typedef struct {
    int step;
    int f4;
    char pad8[0x3c];
    Record records[RECORD_COUNT];
    int changed;
} RecordTable;

extern state_02053544_t data_02105b70;
extern Dialog data_ov016_021bac38;
extern RecordTable data_ov016_021b9740;
extern const char data_ov016_021b92b4[];

extern int func_02007218(void);
extern char *func_0202c0c0(int id);
extern int func_02037208(int a0, int a1, int a2, int a3);
extern void func_02052e90(void *self, int low, int high);
extern long long func_02052f88(int self);
extern int func_02053544(state_02053544_t *p, int low, int high);
extern void func_020945f4(void *dst, int value, int size);
extern int OS_SPrintf(char *buffer, const char *format, ...);
extern void func_ov016_021b3a78(u16 *out, u32 low, u32 high);
extern int func_ov016_021b5544(Dialog *dialog, int flags, char *text);

static inline u64 pack(u32 high, u32 low) {
    return ((u64)high << 32) | low;
}

int func_ov016_021b4c14(CodeInput *input, int key) {
    switch (key) {
    case KEY_BACK: {
        u32 planes = (DISPCNT & 0x1f00) >> 8;
        DISPCNT = (DISPCNT & ~0x1f00) | ((planes & ~2) << 8);
        planes = (DISPCNT_SUB & 0x1f00) >> 8;
        DISPCNT_SUB = (DISPCNT_SUB & ~0x1f00) | ((planes & ~0x10) << 8);
        func_02037208(0x42, -1, 0, 1);
        input->state = 2;
        break;
    }
    case KEY_LEFT:
        if (input->position > 0) {
            input->position--;
            func_02037208(0x38, -1, 0, 1);
        }
        break;
    case KEY_RIGHT:
        if (input->position < CODE_DIGITS - 1) {
            input->position++;
            func_02037208(0x38, -1, 0, 1);
        }
        break;
    case KEY_CLEAR:
        input->position = 0;
        input->low = input->high = -1;
        func_02037208(0x3a, -1, 0, 1);
        break;
    case KEY_ENTER: {
        Record *record;
        u16 groups[3];
        u64 entered = pack(input->high, input->low);
        u64 rest = entered;
        u64 value = 0;
        u64 power = 1;
        u64 own;
        int i, slot;
        RecordTable *table = &data_ov016_021b9740;

        for (i = 0; i < CODE_DIGITS; i++) {
            u64 digit = rest & 0xf;
            if (digit == NO_DIGIT) {
                func_02037208(0x43, -1, 0, 1);
                return 0;
            }
            rest >>= 4;
            value += digit * power;
            power *= 10;
        }
        own = pack(input->ownHigh, input->ownLow);
        if (own == entered) {
            func_02037208(0x43, -1, 0, 1);
            func_ov016_021b5544(&data_ov016_021bac38, 1, func_0202c0c0(0x677));
            return 0;
        }
        if (func_02053544(&data_02105b70, (u32)value, (u32)(value >> 32)) == 0) {
            func_02037208(0x43, -1, 0, 1);
            func_ov016_021b5544(&data_ov016_021bac38, 1, func_0202c0c0(0x677));
            return 0;
        }
        record = table->records;
        for (slot = 0; slot < RECORD_COUNT; slot++, record++) {
            if (value == func_02052f88((int)record)) {
                func_02037208(0x43, -1, 0, 1);
                func_ov016_021b5544(&data_ov016_021bac38, 1, func_0202c0c0(0x6b2));
                return 0;
            }
            if (record->used == 0) {
                func_020945f4(record, 0, sizeof(Record));
                break;
            }
        }
        if (slot < RECORD_COUNT) {
            func_02052e90(record, (u32)value, (u32)(value >> 32));
            /* without the masks the code is shorter than the original */
            func_ov016_021b3a78(groups, value & 0xffffffff, (value & 0xffffffff00000000ULL) >> 32);
            record->flag = 1;
            OS_SPrintf(record->code, data_ov016_021b92b4, groups[2], groups[1], groups[0]);
            record->id = func_02007218();
            record->used = 1;
            func_02037208(0x3a, -1, 0, 1);
            func_ov016_021b5544(&data_ov016_021bac38, 1, func_0202c0c0(0x6b1));
            input->done = table->changed = 1;
            return 0;
        }
        func_02037208(0x43, -1, 0, 1);
        func_ov016_021b5544(&data_ov016_021bac38, 1, func_0202c0c0(0x676));
        return 0;
    }
    default: {
        u32 *word;
        int shift;

        if (input->position < 4) {
            shift = 3 - input->position;
            word = &input->high;
        } else {
            shift = 7 - (input->position - 4);
            word = &input->low;
        }
        shift *= 4;
        *word = (*word & ~(0xfu << shift)) | ((u32)(key - KEY_DIGIT_0) << shift);
        if (input->position == CODE_DIGITS - 1) {
            input->column = 3;      /* on to the enter key */
            input->row = 2;
        }
        if (input->position < CODE_DIGITS - 1) input->position++;
        func_02037208(0x3a, -1, 0, 1);
        break;
    }
    }
    return 0;
}
