#include "../../game/time_formats.h"

extern char gTimeEmptyText[], gTime24HourFormat[], gTimeAmPmNames[];
extern char gTimeDateFormat[], gTime12HourFormat[], gTimeDateTimeFormat[];
extern char gTimeWeekdayNames[], gTimeMonthNames[];

/* Printable ASCII in code order, starting at space. Punctuation precedes digits,
 * then each upper-case letter precedes its lower-case form. The grave accent has weight 0. */
#define WEIGHT(ch, rank) [(ch) - ' '] = (rank)
#define LETTER(upper, lower) WEIGHT(upper, 43 + 2 * ((upper) - 'A')), \
                             WEIGHT(lower, 44 + 2 * ((lower) - 'a'))

unsigned short gAsciiCollationWeights[96] = {
    WEIGHT(' ', 1), WEIGHT('!', 2), WEIGHT('"', 3), WEIGHT('#', 4),
    WEIGHT('$', 5), WEIGHT('%', 6), WEIGHT('&', 7), WEIGHT('\'', 8),
    WEIGHT('(', 9), WEIGHT(')', 10), WEIGHT('*', 11), WEIGHT('+', 12),
    WEIGHT(',', 13), WEIGHT('-', 14), WEIGHT('.', 15), WEIGHT('/', 16),
    WEIGHT(':', 17), WEIGHT(';', 18), WEIGHT('<', 19), WEIGHT('=', 20),
    WEIGHT('>', 21), WEIGHT('?', 22), WEIGHT('@', 23), WEIGHT('[', 24),
    WEIGHT('\\', 25), WEIGHT(']', 26), WEIGHT('^', 27), WEIGHT('_', 28),
    WEIGHT('{', 29), WEIGHT('|', 30), WEIGHT('}', 31), WEIGHT('~', 32),
    WEIGHT('0', 33), WEIGHT('1', 34), WEIGHT('2', 35), WEIGHT('3', 36),
    WEIGHT('4', 37), WEIGHT('5', 38), WEIGHT('6', 39), WEIGHT('7', 40),
    WEIGHT('8', 41), WEIGHT('9', 42),
    LETTER('A', 'a'), LETTER('B', 'b'), LETTER('C', 'c'), LETTER('D', 'd'),
    LETTER('E', 'e'), LETTER('F', 'f'), LETTER('G', 'g'), LETTER('H', 'h'),
    LETTER('I', 'i'), LETTER('J', 'j'), LETTER('K', 'k'), LETTER('L', 'l'),
    LETTER('M', 'm'), LETTER('N', 'n'), LETTER('O', 'o'), LETTER('P', 'p'),
    LETTER('Q', 'q'), LETTER('R', 'r'), LETTER('S', 's'), LETTER('T', 't'),
    LETTER('U', 'u'), LETTER('V', 'v'), LETTER('W', 'w'), LETTER('X', 'x'),
    LETTER('Y', 'y'), LETTER('Z', 'z'),
};

CharacterOrder gAsciiCharacterOrder = {
    0x20, 0x6e, 0, gAsciiCollationWeights,
};

TimeFormats gTimeFormats = {
    gTimeAmPmNames, gTimeDateTimeFormat, gTime12HourFormat, gTimeDateFormat,
    gTime24HourFormat, gTimeWeekdayNames, gTimeMonthNames, gTimeEmptyText,
};
