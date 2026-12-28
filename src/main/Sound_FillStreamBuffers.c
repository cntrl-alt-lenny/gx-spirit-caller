#include <nitro/os_thread.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>

typedef struct { char pad0[4]; short read; char pad6[0x1e]; short written; } Info;
typedef struct Obj {
 char pad0[0x78]; Info *info; char pad7c[4]; char *buffer;
 char pad84[0x2c]; unsigned short flags; char padb2[6]; unsigned short count;
 char padba[7]; unsigned char ready;
} Obj;
typedef Obj self_t;
extern char gSoundLoaderMutex[];
extern Obj *Sound_FindUrgentStream(void);
struct SoundStreamPlayer;           /* the same record in full */
extern int Sound_IsStreamLoaded(struct SoundStreamPlayer *player);
/* a1 is the per-channel buffer table that Sound_DecodeAdpcmSamples takes as a pointer. */
extern int Sound_FillStreamBuffer(self_t *self, char **a1, int a2);

void Sound_FillStreamBuffers(int arg) {
 Obj *p;
 int n = 1;
 if (arg == 0) n = 4;
 while (--n >= 0) {
  OS_LockMutex(gSoundLoaderMutex);
  p = Sound_FindUrgentStream();
  if (p != 0) {
   Info *info = p->info;
   if (p->ready == 0) {
    if (Sound_IsStreamLoaded((struct SoundStreamPlayer *)p) != 0) p->ready = 1;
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
        MIi_CpuClearFast(0, p->buffer + offset + (slot >> 20), 0x200);
        i++;
        offset += 0x1000;
       } while (i < p->count);
      } else {
       char *rows[2];
       rows[0] = p->buffer + (slot >> 20);
       rows[1] = p->buffer + 0x1000 + (slot >> 20);
       Sound_FillStreamBuffer(p, rows, 0);
      }
     }
    }
   }
  }
  OS_UnlockMutex((OSMutex *)gSoundLoaderMutex);
 }
}
