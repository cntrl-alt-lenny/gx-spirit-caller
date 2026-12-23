typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { unsigned unk; unsigned mode:3; unsigned rest:29; } Global;
extern Global data_02104f4c;
extern u8 data_ov005_021b1c8c[], data_ov005_021b1c90[], data_ov005_021b1c94[], data_ov005_021b1c98[], data_ov005_021b1c9c[];
extern char data_ov005_021b1ca0[], data_ov005_021b1cb4[], data_ov005_021b1cc8[], data_ov005_021b1cdc[];
extern int func_020aaddc(const char *s);
extern int func_020ab054(unsigned char *s1, unsigned char *s2, int n);
extern void *func_02006c0c(const char *, int, int);
extern void Task_Invoke(void *p);
extern void func_02094504(int, void *, unsigned int);
#define BE(p) ((((const u8 *)(p))[0] << 8) + ((const u8 *)(p))[1])
static inline int compare(u8 *s, u8 *words, int off)
{
 return func_020ab054(s, words + off, func_020aaddc((char *)words + off));
}
int func_ov005_021afba0(void *unused, const char *text)
{
 int len, i, k, flag, count;
 u8 *words; int repeat; int pos, low, high; u16 *index; int cmp; int start;
 char buf[32];
 len = func_020aaddc(text); flag = 0;
 if (data_02104f4c.mode == 0) {
  count = len / 2;
  for (i = 0; i < count; i++) {
   low = 0; high = 0x22a;
   if (BE(text + i * 2) == BE(data_ov005_021b1c8c)) { flag = 0; continue; }
   if (BE(text + i * 2) == BE(data_ov005_021b1c90) || BE(text + i * 2) == BE(data_ov005_021b1c94) ||
       (BE(text + i * 2) >= BE(data_ov005_021b1c98) && BE(text + i * 2) <= BE(data_ov005_021b1c9c))) {
    if (flag != 0) repeat = 1;
    else { flag = 1; repeat = 0; }
   } else { flag = 0; repeat = 0; }
   words = func_02006c0c(data_ov005_021b1ca0, 4, 0);
   index = func_02006c0c(data_ov005_021b1cb4, 4, 0);
   while (high >= low) {
    u8 *word;
    pos = (low + high) / 2;
    word = &words[index[pos]];
    cmp = func_020ab054((u8 *)text + i * 2, word, func_020aaddc((char *)word));
    if (cmp == 0) { Task_Invoke(words); Task_Invoke(index); return 0; }
    if (cmp < 0) high = pos - 1; else low = pos + 1;
   }
   Task_Invoke(words); Task_Invoke(index);
   if (flag != 0 && repeat == 0) {
    int j, valid;
    func_02094504(0, buf, 32);
    words = func_02006c0c(data_ov005_021b1cc8, 4, 0);
    index = func_02006c0c(data_ov005_021b1cdc, 4, 0);
    j = 0; valid = 1;
    while (valid != 0) {
     u16 c = BE(text + (i + j) * 2);
     if (c == 0x8140) buf[j] = 0x20;
     else if (c == 0x8190) buf[j] = 0x24;
     else if (c == 0x8197) buf[j] = 0x40;
     else if (c >= 0x824f && c <= 0x8258) buf[j] = c - 0x821f;
     else if (c >= 0x8260 && c <= 0x8279) buf[j] = c - 0x81ff;
     else if (c >= 0x8281 && c <= 0x829a) buf[j] = c - 0x8220;
     else valid = 0;
     j++;
    }
    buf[j] = 0;
    low = 0; high = 0x5a5;
    while (high >= low) {
     u8 *word;
     pos = (low + high) / 2;
     word = &words[index[pos]];
     cmp = func_020ab054((u8 *)buf, word, func_020aaddc((char *)word));
     if (cmp == 0) { Task_Invoke(words); Task_Invoke(index); return 0; }
     if (cmp < 0) high = pos - 1; else low = pos + 1;
    }
    Task_Invoke(words); Task_Invoke(index);
   }
  }
 } else {
  for (k = 0; k < len; k++) {
   char c = text[k];
   if (c >= 0x41 && c <= 0x5a) buf[k] = c + 0x20;
   else {
    switch ((u8)c) {
    case 0x8c:
    case 0xc0: case 0xc1: case 0xc2: case 0xc4: case 0xc7:
    case 0xc8: case 0xc9: case 0xca: case 0xcb: case 0xcc: case 0xcd: case 0xce: case 0xcf:
    case 0xd1: case 0xd2: case 0xd3: case 0xd4: case 0xd6: case 0xd9: case 0xda: case 0xdb: case 0xdc:
     buf[k] = (u8)c + 0x20; break;
    default: buf[k] = c; break;
    }
   }
  }
  words = func_02006c0c(data_ov005_021b1cc8, 4, 0);
  index = func_02006c0c(data_ov005_021b1cdc, 4, 0);
  for (repeat = 0; repeat < len; repeat++) {
   low = 0; high = 0x5a5;
   while (high >= low) {
    i = (low + high) / 2;
    cmp = compare((u8 *)buf + repeat, words, index[i]);
    if (cmp == 0) { Task_Invoke(words); Task_Invoke(index); return 0; }
    if (cmp < 0) high = i - 1; else low = i + 1;
   }
   while (1) {
    if (buf[repeat] == 0x20 || buf[repeat] == 0) break;
    repeat++;
   }
  }
  Task_Invoke(words); Task_Invoke(index);
 }
 return 1;
}
