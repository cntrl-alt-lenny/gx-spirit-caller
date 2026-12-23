/* func_ov004_021fd254: step the sending side of the wireless program download.
 * Follows the sender's own state, watches which consoles are in each stage,
 * and once the sender has stopped, moves on to the data share. */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 command;
    u16 block;
    u8 data[0x40];
} Packet;

/* Only the first member is known here: the path of the program file to send. */
typedef struct {
    const char *path;
} Program;

typedef struct {
    u8 sendBuffer[0x100];
    Packet received[2];
    u8 unk_188[0x7c];
    unsigned int timeout;
    int hasReceived[16];
    u8 unk_248[0x402];
    u16 channel;
    u8 unk_64c[0x444];
    u8 state;
    u8 prevState;
    u8 id;
    u8 connected;
    u8 unk_a94[0x1c];
    Packet *sendPacket;
    Program program;
} ShareWork;

extern ShareWork *data_ov004_02293c6c;

extern u16 func_ov004_021fadb0(int stage);
extern u16 func_ov004_021fae0c(void);
extern void func_ov004_021fb174(void);
extern void func_ov004_021fb190(void);
extern int func_ov004_021fb298(void);
extern void func_ov004_021fb738(Program *program, u16 channel);
extern int func_ov004_021fb8f8(void);
extern int func_ov004_021fc2ac(void);

void func_ov004_021fd254(void) {
    switch (func_ov004_021fae0c()) {
    case 1:
        func_ov004_021fb738(&data_ov004_02293c6c->program, data_ov004_02293c6c->channel);
        break;
    case 2:
        if (func_ov004_021fadb0(2)) {
            data_ov004_02293c6c->state = 5;
        } else if (func_ov004_021fadb0(3) || func_ov004_021fadb0(4)) {
            data_ov004_02293c6c->state = 6;
        } else if (data_ov004_02293c6c->state == 5) {
            if (!func_ov004_021fadb0(2)) {
                data_ov004_02293c6c->state = 0xd;
            }
        }
        break;
    case 3:
        if (func_ov004_021fb298()) {
            func_ov004_021fb190();
        } else if (data_ov004_02293c6c->state == 6 || data_ov004_02293c6c->state == 7) {
            if (!func_ov004_021fadb0(3)) {
                data_ov004_02293c6c->state = 0x12;
            }
        }
        break;
    case 5:
        data_ov004_02293c6c->state = 7;
        break;
    case 7:
        func_ov004_021fb174();
        data_ov004_02293c6c->state = 1;
        break;
    case 0:
        switch (func_ov004_021fc2ac()) {
        case 3:
            break;
        case 1:
            func_ov004_021fb8f8();
            break;
        case 0:
            data_ov004_02293c6c->state = 0x1f;
            break;
        default:
            data_ov004_02293c6c->state = 0x1f;
            break;
        }
        break;
    }
}
