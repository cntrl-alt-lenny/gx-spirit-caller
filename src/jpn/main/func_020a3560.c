extern unsigned short *data_021a9818;
unsigned char func_020a3560(void) {
 int a,b,c,d;
 a=data_021a9818[9]?2:0; b=data_021a9818[7]?1:0;
 c=data_021a9818[10]?4:0; d=data_021a9818[11]?8:0;
 return d|(c|(b|a));
}
