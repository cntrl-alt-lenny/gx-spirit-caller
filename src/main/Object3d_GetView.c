/* The draw loop selects one of two cameras. */
extern char data_0218fd10[];

void *Object3d_GetView(int index) {
    if (index < 0 || index >= 2) {
        return 0;
    }
    return data_0218fd10 + index * 0xb8;
}
