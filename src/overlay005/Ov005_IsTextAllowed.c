#include "game/ov005_strings.h"
#include "game/ov005_local.h"
#include <runtime/string_compare.h>

/* The bad words are sorted, and the index has the offset of each one. */
#define BAD_WORDS_JAPANESE 0x22b
#define BAD_WORDS 0x5a6

#define FREE_WORDS() \
    Memory_Free(words); \
    Memory_Free(index)

/* Compares only as many letters as the bad word has. */
static inline int compareWithWord(u8 *text, u8 *words, int offset) {
    return strncmp(text, words + offset, Runtime_GetStringLength((char *)words + offset));
}

/* Looks for bad words. In Japanese they may be anywhere; a word of Latin letters, which have two
 * bytes there, is also compared with the list of the other languages. In those a bad word has to be
 * at the start of a word. */
int Ov005_IsTextAllowed(Keyboard *keyboard, const char *text) {
    int length, i, k, isLatin, count;
    u8 *words;
    int isSameWord;                 /* in the second part, the place in the text */
    int middle, low, high;
    u16 *index;
    int order;
    char word[32];

    length = Runtime_GetStringLength(text);
    isLatin = 0;
    if (gSave.language == LANGUAGE_JAPANESE) {
        count = length / 2;
        for (i = 0; i < count; i++) {
            low = 0;
            high = BAD_WORDS_JAPANESE - 1;
            if (LETTER_AT(text + i * 2) == LETTER_AT(gOv005_LetterSpace)) {
                isLatin = 0;
                continue;
            }
            if (LETTER_AT(text + i * 2) == LETTER_AT(gOv005_LetterDollar)
                || LETTER_AT(text + i * 2) == LETTER_AT(gOv005_LetterAt)
                || (LETTER_AT(text + i * 2) >= LETTER_AT(gOv005_LetterZero)
                    && LETTER_AT(text + i * 2) <= LETTER_AT(gOv005_LetterZ))) {
                if (isLatin != 0) {
                    isSameWord = 1;
                } else {
                    isLatin = 1;
                    isSameWord = 0;
                }
            } else {
                isLatin = 0;
                isSameWord = 0;
            }
            words = File_Load(gOv005_PathBwTextJ, 4, 0);
            index = File_Load(gOv005_PathBwIndxJ, 4, 0);
            while (high >= low) {
                u8 *badWord;

                middle = (low + high) / 2;
                badWord = &words[index[middle]];
                order = strncmp((u8 *)text + i * 2, badWord, Runtime_GetStringLength((char *)badWord));
                if (order == 0) {
                    FREE_WORDS();
                    return 0;
                }
                if (order < 0) {
                    high = middle - 1;
                } else {
                    low = middle + 1;
                }
            }
            FREE_WORDS();
            if (isLatin != 0 && isSameWord == 0) {
                int j, isInWord;

                MIi_CpuClearFast(0, word, 32);
                words = File_Load(gOv005_PathBwTextE, 4, 0);
                index = File_Load(gOv005_PathBwIndxE, 4, 0);
                j = 0;
                isInWord = 1;
                /* From Shift-JIS to ASCII, capital letters to small ones. 0x8140 is the space,
                 * 0x8190 $ and 0x8197 @; the digits start at 0x824f, A at 0x8260, a at 0x8281. */
                while (isInWord != 0) {
                    u16 letter = LETTER_AT(text + (i + j) * 2);

                    if (letter == 0x8140) {
                        word[j] = ' ';
                    } else if (letter == 0x8190) {
                        word[j] = '$';
                    } else if (letter == 0x8197) {
                        word[j] = '@';
                    } else if (letter >= 0x824f && letter <= 0x8258) {
                        word[j] = letter - 0x824f + '0';
                    } else if (letter >= 0x8260 && letter <= 0x8279) {
                        word[j] = letter - 0x8260 + 'a';
                    } else if (letter >= 0x8281 && letter <= 0x829a) {
                        word[j] = letter - 0x8281 + 'a';
                    } else {
                        isInWord = 0;
                    }
                    j++;
                }
                word[j] = 0;
                low = 0;
                high = BAD_WORDS - 1;
                while (high >= low) {
                    u8 *badWord;

                    middle = (low + high) / 2;
                    badWord = &words[index[middle]];
                    order = strncmp((u8 *)word, badWord, Runtime_GetStringLength((char *)badWord));
                    if (order == 0) {
                        FREE_WORDS();
                        return 0;
                    }
                    if (order < 0) {
                        high = middle - 1;
                    } else {
                        low = middle + 1;
                    }
                }
                FREE_WORDS();
            }
        }
    } else {
        for (k = 0; k < length; k++) {
            char letter = text[k];

            if (letter >= 'A' && letter <= 'Z') {
                word[k] = letter + ('a' - 'A');
            } else {
                switch ((u8)letter) {
                /* Capital letters with accents, in the code page 1252. */
                case 0x8c:
                case 0xc0:
                case 0xc1:
                case 0xc2:
                case 0xc4:
                case 0xc7:
                case 0xc8:
                case 0xc9:
                case 0xca:
                case 0xcb:
                case 0xcc:
                case 0xcd:
                case 0xce:
                case 0xcf:
                case 0xd1:
                case 0xd2:
                case 0xd3:
                case 0xd4:
                case 0xd6:
                case 0xd9:
                case 0xda:
                case 0xdb:
                case 0xdc:
                    word[k] = (u8)letter + ('a' - 'A');
                    break;
                default:
                    word[k] = letter;
                    break;
                }
            }
        }
        words = File_Load(gOv005_PathBwTextE, 4, 0);
        index = File_Load(gOv005_PathBwIndxE, 4, 0);
        for (isSameWord = 0; isSameWord < length; isSameWord++) {
            low = 0;
            high = BAD_WORDS - 1;
            while (high >= low) {
                i = (low + high) / 2;       /* middle does not match here */
                order = compareWithWord((u8 *)word + isSameWord, words, index[i]);
                if (order == 0) {
                    FREE_WORDS();
                    return 0;
                }
                if (order < 0) {
                    high = i - 1;
                } else {
                    low = i + 1;
                }
            }
            while (1) {
                if (word[isSameWord] == ' ' || word[isSameWord] == 0) {
                    break;
                }
                isSameWord++;
            }
        }
        FREE_WORDS();
    }
    return 1;
}
