typedef unsigned int u32;
struct State { char pad[0x270]; u32 flags; unsigned low:13; unsigned stage:8; unsigned high:11; u32 f278,f27c,f280,f284; int timer; };
struct Main { char pad[0x2b0]; unsigned low:13; unsigned stage:8; unsigned high:11; };
extern struct State data_ov011_021d3f5c;
extern struct Main data_ov011_021d3f20;
extern short data_020bee8c[];
extern int func_ov011_021cef9c(void),func_ov011_021cf218(void),func_ov000_021af28c(void),func_ov011_021cfaac(void);
extern char *func_0202c06c(int id);
extern void func_ov011_021cef84(void),func_ov011_021cc734(void),func_ov011_021cdad0(void),func_ov011_021c9ca0(void),func_ov011_021c9c80(void),func_ov011_021cd574(void),func_ov011_021ca520(void),func_ov011_021ca59c(void),func_ov011_021cb154(void);
extern void func_ov000_021ab484(int,int),func_ov000_021ab440(int,int),func_ov000_021ab4cc(int,int),func_ov000_021ab40c(int,int),func_ov000_021ab818(void),func_ov000_021acd6c(unsigned int),func_ov000_021ace18(int),func_ov000_021adc64(char *,int);
/* The original supplies only r0 to this three-argument definition. */
extern void func_ov011_021ce260();
void func_ov011_021cfb08(void) {
 struct State *s = &data_ov011_021d3f5c;
 int v, x;
 switch (data_ov011_021d3f20.stage) {
 case 1:
  if (!func_ov011_021cef9c()) return;
  func_ov011_021cef84(); func_ov011_021cc734(); func_ov011_021cdad0(); s->stage++; break;
 case 2:
  v=s->timer; func_ov000_021ab484(0,63); func_ov000_021ab440(0,63);
  if (v==0) func_ov011_021c9ca0();
  if (v>=256) { x=v-256; if (x>256) x=256; func_ov000_021ab4cc(0, data_020bee8c[(((x << 14) / 256) >> 4)*2] << 4 >> 12); }
  s->timer=v+20;
  if (s->timer>512) { s->timer=0; s->stage++; func_ov000_021ab4cc(0,16); func_ov000_021ab818(); func_ov011_021ce260(1); func_ov000_021acd6c(1); func_ov000_021ace18(0); } break;
 case 3:
  v=s->timer+8; if(v>255) v=255; s->timer=v; func_ov000_021ab40c(0,8);
  func_ov000_021ab4cc(0,data_020bee8c[(((v << 14)/255+0x4000)>>4)*2] << 4 >> 12);
  if(v==255) { func_ov011_021c9c80(); func_ov011_021cfaac(); s->timer=0; func_ov011_021ca520(); } func_ov011_021cd574(); break;
 case 4:
  v=s->timer; if(v==0) func_ov011_021c9ca0(); v+=16; if(v>255) v=255; s->timer=v; func_ov000_021ab40c(0,1);
  func_ov000_021ab4cc(0,data_020bee8c[(((v << 14)/255)>>4)*2] << 4 >> 12);
  if(v==255 && !func_ov000_021af28c()) { s->stage++; s->timer=512; func_ov000_021ab4cc(0,16); func_ov000_021ab818(); func_ov011_021ce260(0); func_ov000_021acd6c(0); func_ov000_021ace18(0); func_ov011_021c9c80(); } func_ov011_021cd574(); break;
 case 5:
  v=s->timer-20; if(v<0) v=0; s->timer=v; func_ov000_021ab484(0,63); func_ov000_021ab440(0,63);
  if(v>=256) { x=v-256; if(x>256) x=256; func_ov000_021ab4cc(0,data_020bee8c[(((x << 14)/256)>>4)*2] << 4 >> 12); }
  if(v<256) { s->timer=0; func_ov000_021ab4cc(0,0); if(func_ov011_021cf218()) func_ov000_021adc64(func_0202c06c(0x4b3),0); s->f280 |= 0x200; func_ov011_021cb154(); s->flags |= 0x10000; func_ov011_021cfaac(); func_ov011_021ca59c(); } break;
 }
}

