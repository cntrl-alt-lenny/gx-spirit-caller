extern int data_02191e30[2];

void Layer_SetSpriteMapping(int arg0, int arg1) {
    if (arg0 == 4) {
        goto set0;
    }
    if (arg0 == 9) {
        data_02191e30[1] = arg1;
    }
    return;
set0:
    data_02191e30[0] = arg1;
}
