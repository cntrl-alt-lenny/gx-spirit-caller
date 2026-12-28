extern int gObjSizeToShape[][4];

int OBJSizeToShape(unsigned char *p) {
    return gObjSizeToShape[p[1]][p[0]];
}
