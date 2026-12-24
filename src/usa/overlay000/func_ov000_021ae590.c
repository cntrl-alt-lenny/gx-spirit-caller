typedef struct { unsigned low:12, value:4, middle:8, high:8; } Selection;
typedef union {
 unsigned raw;
 struct { unsigned low:9, mode:2, bit11:1, confirm:1, mid:8, index:2, high:9; } bits;
} Flags;
typedef struct { char pad[0x2a4]; Flags flags; Selection selection; } Initial;
typedef struct { unsigned int f_0; char _pad_4[4]; unsigned int f_8; } state_2bit_t;
typedef struct { char pad[0x154]; state_2bit_t sub; char pad2[0x10c]; Flags flags; Selection selection; } State;
typedef struct { short x,y,w,h; } Entry;
typedef struct { Entry header; Entry entries[4]; } Table;
extern Initial data_ov000_021c74ac;
extern State data_ov000_021c74e4;
extern Table data_ov000_021b55c0[];
extern unsigned short data_02104acc[];
extern unsigned int func_02006160(void);
extern unsigned int func_02006148(void);
extern void func_020060f4(int *,int *);
extern void func_ov000_021ae3cc(void);
extern void func_ov000_021ae548(void);
extern unsigned int func_ov000_021ac680(void *p);
extern void func_ov000_021ac690(state_2bit_t *p);
extern int func_020371b8(int,int,int,int);
void func_ov000_021ae590(void) {
 State *s;
 int mode = data_ov000_021c74ac.flags.bits.index;
 Entry *entries = data_ov000_021b55c0[mode].entries;
 int selection = data_ov000_021c74ac.selection.value;
 int count = mode + 2;
 s = &data_ov000_021c74e4;
 int x,y,i;
 if (func_02006160() || func_02006148()) {
  func_020060f4(&x,&y);
  for(i=0;i<count;i++) {
   if(y >= entries[i].y && y < entries[i].y+entries[i].h && x >= entries[i].x && x < entries[i].x+entries[i].w) {
    selection=i+1;
    s->flags.raw |= 0x800;
    func_ov000_021ae3cc();
    if(func_02006160() && s->selection.value == (unsigned char)selection) {
     s->flags.raw |= 0x1000;
     func_020371b8(0x3a,-1,0,1);
    } else {
     s->selection.value=(unsigned char)selection;
    }
   }
  }
  if(func_ov000_021ac680(&s->sub)) {
   s->selection.value=0;
   s->selection.middle=255;
   s->selection.high=6;
   func_ov000_021ac690(&s->sub);
   func_020371b8(0x43,-1,0,1);
  }
 } else {
  unsigned keys=data_02104acc[0x2a];
  if(keys & 0x40) {
   if(selection--==1) selection=count;
   s->flags.raw |= 0x800;
   func_ov000_021ae3cc();
   func_ov000_021ae548();
  } else if(keys & 0x80) {
   selection++;
   if(selection==count+1) selection=1;
   s->flags.raw |= 0x800;
   func_ov000_021ae3cc();
   func_ov000_021ae548();
  } else if(keys & 1) {
   s->flags.raw |= 0x1000;
  } else if(keys & 2) {
   if(s->flags.bits.index==0 || s->flags.bits.mode!=0) {
    func_020371b8(0x43,-1,0,1);
    s->selection.high=6;
    s->selection.middle=255;
    if(s->flags.bits.mode!=0) selection=0; else selection=2;
   }
  }
  s->selection.value=(unsigned char)selection;
 }
 if(s->flags.bits.confirm) {
  func_020371b8(0x3a,-1,0,1);
  s->selection.middle=255;
  s->selection.high++;
 }
}



