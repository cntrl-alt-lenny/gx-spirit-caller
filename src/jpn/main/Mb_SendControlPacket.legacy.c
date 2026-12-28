extern unsigned char *gMbWork;
extern unsigned char *Mb_WriteParentCommand(unsigned char *src,void *dst);
extern int Mb_SendPacket(int size, int aids, void *packet);
int Mb_SendControlPacket(int a,int b) {
 unsigned char value=a;
 Mb_WriteParentCommand(&value,gMbWork);
 return Mb_SendPacket(6,b,gMbWork);
}
