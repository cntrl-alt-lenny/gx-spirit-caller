#include <nitro/os_thread.h>
typedef struct { char pad0[4]; short read; char pad6[0x1e]; short written; } Info;
typedef struct Obj {
 char pad0[0x78]; Info *info; char pad7c[4]; char *buffer;
 char pad84[0x2c]; unsigned short flags; char padb2[6]; unsigned short count;
 char padba[7]; unsigned char ready;
} Obj;
typedef Obj self_t;
typedef Obj A;
extern char data_0219b384[];
extern void func_020927b8(char *self);
extern void func_02092748(OSMutex *mutex);
extern Obj *func_0203b880(void);
extern int func_0203c698(A *p);
/* a1 is the per-channel buffer table that func_0203b3b8 takes as a pointer. */
extern int func_0203b774(self_t *self, char **a1, int a2);
extern void func_02094504(int value, void *dest, unsigned int size);

void func_0203b8fc(int arg) {
 Obj *p;
 int n = 1;
 if (arg == 0) n = 4;
 while (--n >= 0) {
  func_020927b8(data_0219b384);
  p = func_0203b880();
  if (p != 0) {
   Info *info = p->info;
   if (p->ready == 0) {
    if (func_0203c698(p) != 0) p->ready = 1;
   }
   if ((p->flags & 0x8000) && !(p->flags & 0x2010)) {
    int diff = info->read - info->written;
    if (diff < 7) {
     if (diff < 0) p->flags |= 0x10;
     else {
      unsigned int slot = (unsigned int)info->read << 29;
      if (p->flags & 3) {
       int i = 0;
       int offset = 0;
       do {
        func_02094504(0, p->buffer + offset + (slot >> 20), 0x200);
        i++;
        offset += 0x1000;
       } while (i < p->count);
      } else {
       char *rows[2];
       rows[0] = p->buffer + (slot >> 20);
       rows[1] = p->buffer + 0x1000 + (slot >> 20);
       func_0203b774(p, rows, 0);
      }
     }
    }
   }
  }
  func_02092748((OSMutex *)data_0219b384);
 }
}
