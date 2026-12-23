/* Loads the two cursor graphics: same layout, each with its own mode and offset. */
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *resource;
    int pad4;
    int x, y;
    u16 z;
    u16 pad12;
    u16 mode : 4;
    u16 enabled : 1;
    u16 rest14 : 11;
    u16 pad16;
    u32 a : 7;
    u32 b : 7;
    u32 c : 3;
    u32 rest18 : 15;
    u32 width : 8;
    u32 height : 8;
    u32 rest1c : 16;
    int pad20[2];
} Loader;

typedef struct { void *paths[2]; } CursorFiles;

typedef struct {
    int pad0[8];
    CursorFiles cursors;
    int pad28[15];
} Layout;

extern const Layout data_ov013_021cb670;

extern void *func_02006bf0(void *path, int align, int flags);
extern void func_02013980(void);
extern int func_0201d428(Loader *loader);
extern int func_0201e564(Loader *loader);
extern void Task_Invoke(void *p);

static inline void setLoader(Loader *loader, int mode, int y) {
    loader->mode = mode;
    loader->a = 0;
    loader->b = 0;
    loader->width = 32;
    loader->height = 32;
    loader->x = 0;
    loader->y = y;
    loader->z = loader->x;     /* = 0 does not match */
    loader->enabled = 1;
    loader->c = 3;
}

void func_ov013_021ca07c(int mode) {
    Loader loader;
    CursorFiles files;      /* the original reads both paths up front */

    func_02013980();
    files = data_ov013_021cb670.cursors;

    func_0201d428(&loader);
    setLoader(&loader, 1, 0);
    loader.resource = func_02006bf0(files.paths[0], 4, 0);
    func_0201e564(&loader);
    Task_Invoke(loader.resource);

    func_0201d428(&loader);
    setLoader(&loader, 6, 0x2000);
    loader.resource = func_02006bf0(files.paths[1], 4, 0);
    func_0201e564(&loader);
    Task_Invoke(loader.resource);
}
