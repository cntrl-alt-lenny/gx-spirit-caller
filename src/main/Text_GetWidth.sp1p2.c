/* Text cursor of the font code (52 bytes); width and height are in tiles. */
typedef struct {
    unsigned int width, height;
    int x;
    char rest[0x28];
} TextState;

typedef void (*DrawGlyph)(int *, int, int, int, int, int);

extern void Text_InitArea(TextState *state, int width, int height);
extern void Text_SkipGlyph(int *, int, int, int, int, int);   /* empty function */
extern void Text_Layout(void *state, int text, int dst, int x, int y, int size, DrawGlyph draw);

/* Width of a text in pixels: lay it out with a draw function that does nothing. */
int Text_GetWidth(const char *text, int size) {
    TextState state;

    Text_InitArea(&state, 0x80, 2);
    Text_Layout(&state, (int)text, 0, 0, 0, size, Text_SkipGlyph);
    return state.x;
}
