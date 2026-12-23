typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
 u8 pad[0x4b2]; u8 flags; u8 kind; u8 unused; u8 mode; u8 pad2[2]; u32 value;
} Source;
typedef struct {
 u32 unk; Source *source; u8 *cursor; u8 state; u8 pad; u8 field_e; u8 index; u8 count; u8 serial;
} State;
typedef struct {
 u32 value; u8 flags:2; u8 mode:6; u8 kind; u8 field6; u8 serial; u16 checksum; u8 index; u8 count; u8 size;
} Packet;
extern State data_021a9770;
extern Packet data_021a97a0;
extern u8 data_021a97ae[];
extern u16 data_021a97a8[];
extern void MIi_CpuClear16(int,int,int);
extern void MIi_CpuCopy16(int,int,int);
extern u16 func_020a2b80(void *,int);
extern int WM_SetGameInfo(int,void *,unsigned int,int,unsigned short,unsigned char);
void func_020a2ed8(int a, unsigned short b, unsigned char c) {
 u8 *end=(u8 *)data_021a9770.source+0x358;
 if(data_021a9770.cursor+0x62 <= end) {
  data_021a97a0.size=0x62;
 } else {
  data_021a97a0.size=end-data_021a9770.cursor;
  MIi_CpuClear16(0,(int)(data_021a97ae+data_021a97a0.size),0x62-data_021a97a0.size);
 }
 MIi_CpuCopy16((int)data_021a9770.cursor,(int)data_021a97ae,data_021a97a0.size);
 data_021a97a0.index=data_021a9770.index;
 data_021a97a0.count=data_021a9770.count;
 data_021a97a0.flags=data_021a9770.source->flags;
 data_021a97a0.kind=data_021a9770.source->kind;
 data_021a97a0.field6=data_021a9770.field_e;
 data_021a97a0.value=data_021a9770.source->value;
 data_021a97a0.mode=data_021a9770.source->mode;
 data_021a97a0.serial=data_021a9770.serial++;
 data_021a97a0.checksum=0;
 data_021a97a0.checksum=func_020a2b80(data_021a97a8,0x68);
 data_021a9770.index++;
 if(data_021a9770.index<data_021a9770.count) data_021a9770.cursor+=0x62;
 else data_021a9770.state=4;
 WM_SetGameInfo(0,&data_021a97a0,0x70,a,b,c|3);
}
