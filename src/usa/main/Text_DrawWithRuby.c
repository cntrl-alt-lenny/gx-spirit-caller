#include "../game/text.h"

#define RUBY_SIZE 8             /* the small readings above the text */

/* In $Rbase(ruby), centres both runs over the wider one. The delimiters become string
 * terminators in the caller's copy. Both runs are made of two-byte characters. */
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
            width = baseWidth < rubyCount * RUBY_SIZE ? rubyCount * RUBY_SIZE : baseWidth;
            rubyWidth = rubyCount * RUBY_SIZE;
            Text_DrawWithOutline(&gTextState, (char *)base, tiles,
                x + (width - baseWidth) / 2, y + RUBY_SIZE, size);
            Text_SetColours(15, 0);
            Text_DrawOwn(&gTextState, (char *)ruby, tiles,
                x + (width - rubyWidth) / 2, y, RUBY_SIZE);
            x += width;
        } else {
            signed char *base = string;
            int ch;

            while ((ch = *string) != 0 && ch != '$') {
                string += (ch < 0 ? 1 : 0) + 1;
            }
            *string = 0;
            Text_DrawWithOutline(&gTextState, (char *)base, tiles, x, y + RUBY_SIZE, size);
            x = gTextState.x;
            *string = ch;
        }
    }
}
