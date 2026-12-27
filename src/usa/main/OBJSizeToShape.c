extern int data_020bee08[][4];

int OBJSizeToShape(unsigned char *p) {
    return data_020bee08[p[1]][p[0]];
}
