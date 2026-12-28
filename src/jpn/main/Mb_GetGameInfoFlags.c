extern unsigned short *gMbCommWork;
unsigned char Mb_GetGameInfoFlags(void) {
 int a,b,c,d;
 a=gMbCommWork[9]?2:0; b=gMbCommWork[7]?1:0;
 c=gMbCommWork[10]?4:0; d=gMbCommWork[11]?8:0;
 return d|(c|(b|a));
}
