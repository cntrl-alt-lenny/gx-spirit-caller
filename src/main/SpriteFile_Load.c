/* SpriteFile_Load: thunk — `File_Load(a, 4, 0x0, d)`. */

extern int File_Load(int a, int b, int c);

int SpriteFile_Load(int a) {
    return File_Load(a, 4, 0x0);
}
