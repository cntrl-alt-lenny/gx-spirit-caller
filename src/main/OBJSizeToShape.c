extern int data_020beefc[][4];

int OBJSizeToShape(unsigned char *p) {
    return data_020beefc[p[1]][p[0]];
}
