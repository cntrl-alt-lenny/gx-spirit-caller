/* Text cursor of the font code (52 bytes); width and height are in tiles. */
typedef struct {
    unsigned int width, height;
    int x;
    char rest[0x28];
} TextState;

typedef void (*DrawGlyph)(int *, int, int, int, int, int);

extern void func_02001d0c(TextState *state, int width, int height);
extern void func_02003b14(int *, int, int, int, int, int);   /* empty function */
extern void func_02004ef4(void *state, int text, int dst, int x, int y, int size, DrawGlyph draw);

/* Width of a text in pixels: lay it out with a draw function that does nothing. */
int func_020054a4(const char *text, int size) {
    TextState state;

    func_02001d0c(&state, 0x80, 2);
    func_02004ef4(&state, (int)text, 0, 0, 0, size, func_02003b14);
    return state.x;
}
