/* GsData_IsSocketReadable: minimal pass-through thunk to Gs_IsSocketReadable. */

extern int Gs_IsSocketReadable(int p);

int GsData_IsSocketReadable(int p) {
    return Gs_IsSocketReadable(p);
}
