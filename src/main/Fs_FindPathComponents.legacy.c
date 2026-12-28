#include <nitro/fs_inner.h>

typedef struct State State;
typedef struct { int a; unsigned short b,c; int d; } Entry;
typedef struct { Entry entry; int directory; int length; unsigned char name[128]; } Record;
typedef struct Obj {
    int pad0[2]; State *state; unsigned int flags; int pad10; int result;
    int pad18[2]; Entry current; int parent; Entry request;
    unsigned char *path; int directory; Entry *out;
} Obj;
extern void FSi_SeekDirDirect(void *context, int index);
extern int FSi_StrNICmp(const unsigned char *a, const unsigned char *b, unsigned int n);
static inline int component(int c) { int result = 0; if (c != 0 && c != 0x2f && c != 0x5c) result = 1; return result; }
int Fs_FindPathComponents(void *file) {
    Obj *self = file;
    Record rec;
    unsigned char *path = self->path;
    int directory = self->directory;
    int isdir;
    int length;
    FSi_TranslateCommand(self, 2);
    for (; *path; path += *path != 0) {
        for (length = 0; component(isdir = path[length]); length++) {}
        if (isdir != 0 || directory != 0) isdir = 1;
        if (length == 0) return 1;
        if (path[0] == '.') {
            if (length == 1) {
                path++;
                continue;
            }
            if ((length == 2) & (path[1] == '.')) {
                if (self->current.b != 0) FSi_SeekDirDirect(self, self->parent);
                path += 2;
                continue;
            }
        }
        {
            if (length > 127) return 1;
            self->request.a = (int)&rec;
            *(int *)&self->request.b = 0;
            for (;;) {
                if (FSi_TranslateCommand(self, 3) != 0) return 1;
                if (isdir != rec.directory) continue;
                if (length != rec.length) continue;
                if (FSi_StrNICmp(path, rec.name, length) != 0) continue;
                break;
            }
            if (isdir != 0) {
                self->request = rec.entry;
                path += length;
                FSi_TranslateCommand(self, 2);
            } else {
                if (directory != 0) return 1;
                typedef struct { int a,b; } File;
                *(File *)self->out = *(File *)&rec.entry;
                return 0;
            }
        }

    }
    { int result;
      if (directory == 0) result = 1;
      else { *self->out = self->current; result = 0; }
      return result; }
}




