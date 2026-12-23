typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
 u8 pad[0x358]; u8 field358; u8 pad359; u16 bits; u16 field35c; u8 entries[15][0x16]; u8 pad4a8[8]; u16 sent; u8 pad4b2; u8 kind; u8 version; u8 mode; u8 pad4b6[2]; u32 value;
} Source;
typedef struct {
 u32 unk; Source *source; u8 *cursor; u8 state; u8 pad; u8 field_e; u8 index; u8 count; u8 serial;
} State;
typedef struct {
 u32 value; u8 flags:2; u8 mode:6; u8 kind; u8 field6; u8 serial; u16 checksum; u8 index; u8 padb; u16 fieldc; u16 fielde; u8 pad10[0x58]; u8 tail[8];
} Packet;
extern State data_021a9770;
extern Packet data_021a97a0;
extern int data_021a9768;
extern void (*data_021a976c)(u32);
extern u8 data_021a97b0[];
extern u16 data_021a97a8[];
extern void MIi_CpuClear16(int,int,int);
extern void MIi_CpuCopy16(int,int,int);
extern u16 func_020a2b80(void *,int);
extern int WM_SetGameInfo(int,void *,unsigned int,int,unsigned short,unsigned char);
extern void func_020a2ea8(void);
void func_020a2c04(int a, unsigned short b, unsigned char c) {
 int i; unsigned int count; u8 *dst; int offset; u32 changed; int mask;
 if(data_021a9770.field_e != data_021a9770.source->version) func_020a2ea8();
 data_021a97a0.flags=2;
 data_021a97a0.kind=data_021a9770.source->kind;
 data_021a97a0.field6=data_021a9770.field_e;
 data_021a97a0.value=data_021a9770.source->value;
 data_021a97a0.mode=data_021a9770.source->mode;
 data_021a97a0.serial=data_021a9770.serial++;
 data_021a97a0.index=data_021a9770.source->field358;
 data_021a97a0.fieldc=data_021a9770.source->bits;
 data_021a97a0.fielde=data_021a9770.source->field35c;
 if(data_021a9768==0 && data_021a976c) data_021a976c(data_021a9770.source->value);
 for(i=0;i<8;i++) data_021a97a0.tail[i]=data_021a9770.source->pad4a8[i];
 MIi_CpuClear16(0,(int)data_021a97b0,0x58);
 count=0;
 dst=data_021a97b0;
 changed=(u16)(data_021a9770.source->sent ^ data_021a9770.source->bits);
 for(i=0,offset=0;i<15;i++,offset+=0x16) {
  mask=2<<i;
  if(changed & mask) {
   MIi_CpuCopy16((int)((u8 *)data_021a9770.source->entries+offset),(int)dst,0x16);
   dst+=0x16;
   count++;
   data_021a9770.source->sent |= mask;
   if(count==4) break;
  }
 }
 if(count<4) data_021a97b0[count*0x16] &= ~0xf0;
 data_021a97a0.checksum=0;
 data_021a97a0.checksum=func_020a2b80(data_021a97a8,0x68);
 if(data_021a9770.source->sent==data_021a9770.source->bits) data_021a9770.state=1;
 WM_SetGameInfo(0,&data_021a97a0,0x70,a,b,c|3);
 if(data_021a9768==1 && data_021a976c) data_021a976c(data_021a9770.source->value);
}



