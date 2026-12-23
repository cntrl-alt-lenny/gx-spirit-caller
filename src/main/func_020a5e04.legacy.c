extern int PXI_SendWordByFifo(int,int,int); extern void WaitByLoop(int);
void func_020a5e04(int arg) {
 if(PXI_SendWordByFifo(13,arg,0)==0) return;
 do { WaitByLoop(1); } while(PXI_SendWordByFifo(13,arg,0)!=0);
}
