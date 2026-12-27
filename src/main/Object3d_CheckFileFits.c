extern int File_FitsMemory(const char *path, int alignment);

int Object3d_CheckFileFits(const char *path) {
    return File_FitsMemory(path, (int)~3);
}
