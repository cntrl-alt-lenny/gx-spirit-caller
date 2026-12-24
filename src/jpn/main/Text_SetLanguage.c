/* Text_SetLanguage: store 1 to `*gTextSettings` if arg > 0, else store 0. */

extern int gTextSettings;

void Text_SetLanguage(int arg) {
    gTextSettings = (arg > 0) ? 1 : 0;
}
