typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char _pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
extern state_t data_02102bb0;
extern void func_02001cec(state_t *p, int a, int b);
extern void func_0200506c(int a0,char *a1,int a2,int a3,int a4,int a5);
extern int func_02005488(char *text,int font);
extern void func_02094410(int value,void *dst,int size);
extern void func_0209445c(int *src,int *dst,unsigned int count);
void func_ov017_021b4234(int tile, char *buf, char *text, int size, int flags) {
    int width = size / 8;
    int align = flags & 3;
    int font = flags >> 2;
    char *dst;
    int i;
    if (font == 0) font = 12;
    func_02094410(0,buf,size);
    func_02001cec(&data_02102bb0,width/8,2);
    switch (align) {
    case 0: func_0200506c((int)&data_02102bb0,text,(int)buf,2,2,font); break;
    case 1: func_0200506c((int)&data_02102bb0,text,(int)buf,(width-func_02005488(text,font))/2,1,font); break;
    case 2: func_0200506c((int)&data_02102bb0,text,(int)buf,width-func_02005488(text,font)-2,2,font); break;
    }
    dst = (char *)(0x6600000 + (tile << 7));
    func_02094410(0,dst,size);
    i=0;
    if ((width/32)*2 <= 0) return;
    do {
        func_0209445c((int *)(buf+((i/2)*256)/2),(int *)(dst+(i*256)/2),128);
        func_0209445c((int *)(buf+(width*8)/2+((i/2)*256)/2),(int *)(dst+((i+1)*256)/2),128);
        i+=2;
    } while (i<(width/32)*2);
}









