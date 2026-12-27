#include "../game/text.h"

/* In $Rbase(ruby), centre both runs over the wider one. The delimiters become
 * string terminators in the caller's copy. */
void Text_DrawWithRuby(signed char *string, char *tiles, int x, int y, int size) {
    while (*string) {
        if (*string == '$' && string[1] == 'R') {
            int rubyCount = 0;
            int baseCount = 0;
            signed char *base;
            signed char *ruby;
            int rubyWidth;
            int width;
            int baseWidth;

            string += 2;
            base = string;
            while (*string != '(') {
                string += 2;
                ++baseCount;
            }
            *string++ = 0;
            ruby = string;
            while (*string != ')') {
                string += 2;
                ++rubyCount;
            }
            *string++ = 0;
            baseWidth = size * baseCount;
            width = baseWidth < rubyCount * 8 ? rubyCount * 8 : baseWidth;
            rubyWidth = rubyCount * 8;
            Text_DrawWithOutline(&gTextState, (char *)base, tiles,
                x + (width - baseWidth) / 2, y + 8, size);
            Text_SetColours(15, 0);
            Text_DrawOwn(&gTextState, (char *)ruby, tiles,
                x + (width - rubyWidth) / 2, y, 8);
            x += width;
        } else {
            signed char *base = string;
            int ch;

            while ((ch = *string) != 0 && ch != '$') {
                string += (ch < 0 ? 1 : 0) + 1;
            }
            *string = 0;
            Text_DrawWithOutline(&gTextState, (char *)base, tiles, x, y + 8, size);
            x = gTextState.x;
            *string = ch;
        }
    }
}
