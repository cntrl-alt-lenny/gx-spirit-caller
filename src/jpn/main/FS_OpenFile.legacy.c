typedef struct {
    int a;
    int b;
} Pair;

extern int FS_ConvertPathToFileID(Pair *out, const char *name);
extern int FS_OpenFileFast(void *self, Pair p);

/* Open the file called name: look its ID up, then open by ID. */
int FS_OpenFile(void *self, const char *name) {
    Pair p;
    if (FS_ConvertPathToFileID(&p, name) != 0 && FS_OpenFileFast(self, p) != 0) {
        return 1;
    }
    return 0;
}
