typedef struct {
    char pad0[0xe7];
    unsigned char fieldE7;
    char padE8[0xd];
    unsigned char fieldF5;
    unsigned char fieldF6;
} Ov004Settings;

extern Ov004Settings *func_ov004_021f8b00(void);

int func_ov004_021f13a4(int item)
{
    Ov004Settings *settings = func_ov004_021f8b00();
    int result = 1;

    switch (item) {
    case 7:
        if (settings->fieldF5 == 0) {
            result = 0;
        }
        break;
    case 0:
    case 1:
        if ((unsigned char)(settings->fieldE7 + 0xff) <= 1) {
            result = 0;
        }
        break;
    case 4:
    case 5:
    case 6:
        if (settings->fieldF5 != 0) {
            result = 0;
        }
        break;
    case 9:
    case 10:
        if (settings->fieldF6 != 0) {
            result = 0;
        }
        break;
    }
    return result;
}
