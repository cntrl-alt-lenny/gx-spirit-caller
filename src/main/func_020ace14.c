typedef struct File {
    int f0;
    unsigned int pad0 : 2;
    unsigned int sub : 3;
    unsigned int kind : 2;
    unsigned int mode : 3;
    unsigned int orientation : 2;
    unsigned int rest : 20;
} File;

int func_020ace14(File *stream, int value) {
    int result;

    if (stream == 0 || stream->mode == 0) {
        return 0;
    }
    switch (stream->orientation) {
    case 0:
        if (value > 0) {
            stream->orientation = 2;
        } else if (value < 0) {
            stream->orientation = 1;
        }
        result = value;
        break;
    case 1:
        result = -1;
        break;
    case 2:
        result = 1;
        break;
    default:
        result = value;
        break;
    }
    return result;
}
