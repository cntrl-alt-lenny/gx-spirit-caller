# Readability pilot: overlay 20, the quiz (EUR)

Names, types, constants, comments and layout only; the compiled `ov020_quiz.c` is identical to the
one before the clean-up. It tested the standard in [`docs/source-style.md`](../source-style.md).

## Is it the quiz?

Yes. An older map says "Deck Edit"; nothing was taken from it.

- Its own data holds the paths `/Quiz/quiz.LZncgr`, `/Quiz/QUIZ_Exam_#.bin`, `QUIZ_True0`,
  `QUIZ_False0` and so on. Those files hold 261 questions such as "To Normal Summon ..., what
  cards must you Tribute?" with right and wrong answers.
- It draws game text 0x6eb, "Question %d", and 0x6ec, "Result".
- The table of scenes in main (0x020c4204) has rows {function, overlay, second overlay, Japanese
  name}. The rows for `Ov020_RunQuizScene` and `Ov020_RunQuizCheckScene` say overlay 20 and
  進級試験 (promotion exam) and 進級試験チェック (promotion exam check). Other rows agree with
  their overlays' files (18 title, 22 game over).

## Count

By the strict rule of the audit (a name counts when it holds no 8-digit address), EUR:

| | before | after |
|---|---:|---:|
| functions, overlay 20 | 0 of 49 | 47 of 49 |
| data, overlay 20 | 0 of 49 | 38 of 49 |
| functions, all | 141 of 11,019 | 199 of 11,019 |
| data, all | 4 of 12,041 | 42 of 12,041 |

No partial names. About 60 structure members got a name.

## Functions and data of overlay 20

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov020_021aa4a0` | `Ov020_ExpandNameCodes` | Body: replaces @c, @a, @t codes by card, attribute and type names; the question files hold such codes | sure |
| `func_ov020_021aa67c` | `Ov020_MakeQuizPath` | Copies an entry of the /Quiz path table and replaces "#" by a letter of "JEGFIS" | sure |
| `func_ov020_021aa6cc` | `Ov020_LoadQuizIndex` | Loads file 0 of that table, /Quiz/QUIZ_Indx_#.bin | sure |
| `func_ov020_021aa700` | `Ov020_ReadQuizText` | Looks up {offset, size} in the index and reads that part of QUIZ_Exam, True or False | sure |
| `func_ov020_021aa7ac` | `Ov020_IsTouchInRect` | Reads the touch point and compares it with a rectangle | sure |
| `func_ov020_021aa80c` | `Ov020_GetTouchedAnswer` | Tests the three or four answer rectangles; returns the place or -1 | sure |
| `func_ov020_021aa8f0` | `Ov020_AddCellSprites` | Turns a cell into sprites, sets priority and palette, moves the list pointer on | sure |
| `func_ov020_021aa9e8` | `Ov020_LoadCursorBg` | Loads /Quiz/cursor.LZ5bg to main BG2 | likely |
| `func_ov020_021aaa80` | `Ov020_UpdateCursor` | Scrolls BG2 to the answer; called with the cursor member | likely |
| `func_ov020_021aab7c` | `Ov020_LoadUpperBg` | Loads /Quiz/bg_ue.LZ5bg to sub BG3 ("ue" = upper) | sure |
| `func_ov020_021aabf0` | `Ov020_LoadAnswerBg0` | Loads /Quiz/3bg_1 or 4bg_1 to main BG0, by the number of answers | sure |
| `func_ov020_021aac78` | `Ov020_LoadAnswerBg3` | Loads /Quiz/3bg_2 or 4bg_2 to main BG3 | sure |
| `func_ov020_021aad10` | `Ov020_DrawTitle` | Draws game text 0x6eb "Question %d" or 0x6ec "Result" | sure |
| `func_ov020_021aae0c` | `Ov020_HideTitle` | Clears the three map rows of the title | sure |
| `func_ov020_021aae48` | `Ov020_ClearTitle` | Clears the tiles of the title | sure |
| `func_ov020_021aae64` | `Ov020_ShowTitle` | Writes the three map rows of the title | sure |
| `func_ov020_021aaeac` | `Ov020_DrawQuestion` | Reads part 0 of a question (QUIZ_Exam) and draws it | sure |
| `func_ov020_021ab06c` | `Ov020_HideQuestion` | Clears the 18 map rows of the question | sure |
| `func_ov020_021ab0ac` | `Ov020_ClearQuestion` | Clears the tiles of the question | sure |
| `func_ov020_021ab0d8` | `Ov020_ShowQuestionPage` | Writes 18 map rows, 17 further for each page | sure |
| `func_ov020_021ab1dc` | `Ov020_DrawAnswer` | Reads a True or False part and draws it at a place | sure |
| `func_ov020_021ab364` | `Ov020_ShowAnswer` | Writes the map rows of an answer, white palette | sure |
| `func_ov020_021ab3c8` | `Ov020_HideAnswer` | Clears those rows | sure |
| `func_ov020_021ab418` | `Ov020_ClearAnswer` | Clears the tiles of an answer | sure |
| `func_ov020_021ab43c` | `Ov020_ShowAnswerDimmed` | As ShowAnswer with the grey palette; called for wrong answers | sure |
| `func_ov020_021ab4a0` | `Ov020_DrawResultNumber` | Draws the number of a round on the page titled "Result" | sure |
| `func_ov020_021ab5c4` | `Ov020_AddResultMarks` | A circle or cross for each round, by whether the chosen answer is a True text | sure |
| `func_ov020_021ab708` | `Ov020_LoadSpriteGraphics` | Loads the ncgr and nclr of a sprite set | sure |
| `func_ov020_021ab798` | `Ov020_LoadSpriteBanks` | Loads the nanr and ncer of a sprite set | likely |
| `func_ov020_021ab7dc` | `Ov020_FreeSpriteBanks` | Frees those two files | sure |
| `func_ov020_021ab81c` | `Ov020_AddTimeBar` | Up to 16 pieces of cells 4 to 6, by (limit - left) * 16 / limit | sure |
| `func_ov020_021ab8f8` | `Ov020_AddRightMark` | Cell 2, a circle; called for True answers | sure |
| `func_ov020_021ab964` | `Ov020_AddWrongMark` | Cell 3, a cross; called for a wrong chosen answer | sure |
| `func_ov020_021ab9d0` | `Ov020_AddPageButton` | Cell 0 or 1, a button with Y; drawn when the question has pages, and Y turns them | sure |
| `func_ov020_021aba54` | `Ov020_AddRightBar` | Cell 8, a yellow bar; called for True answers | sure |
| `func_ov020_021abac0` | `Ov020_AddWrongBar` | Cell 7, a blue bar; called for False answers | sure |
| `func_ov020_021abb2c` | `Ov020_AddSelectionFrame` | Cell 9, a frame, at the chosen answer | sure |
| `func_ov020_021abb94` | `Ov020_AddMoreArrow` | The animated arrow of quiz_ue; drawn when the question has pages | sure |
| `func_ov020_021abbe8` | `Ov020_InitQuiz` | Step 0: clears the quiz object, sets up the screens, chooses questions | sure |
| `func_ov020_021ac394` | `Ov020_LoadQuizGraphics` | Step 1: calls all the loaders above | sure |
| `func_ov020_021ad780` | `Ov020_FadeOutQuiz` | Step 4: brightness goes to -16, then the layers go off | sure |
| `func_ov020_021ad910` | `Ov020_FinishQuiz` | Step 5: frees the files, stores the result, gives titles | sure |
| `func_ov020_021ada1c` | `Ov020_RunQuizScene` | Runs the step table; entry "promotion exam" of the scene table in main | sure |
| `func_ov020_021ada6c` | `Ov020_RunQuizCheckScene` | Entry "promotion exam check" of that table; only returns 1 | likely |
| `func_ov020_021ada74` | `Ov020_Rgb555ToHsv` | The usual formula, 0 to 359 and 0 to 255 | sure |
| `func_ov020_021adb8c` | `Ov020_HsvToRgb555` | The reverse, six cases of 60 degrees | sure |
| `func_ov020_021add24` | `Ov020_RotateHues` | Converts, adds an angle to the hue modulo 360, converts back | sure |
| `data_ov020_021addc0` | `gOv020_LanguageLetters` | The string "JEGFIS", read with the language number | sure |
| `data_ov020_021addc8` | `gOv020_WrongAnswerTexts` | {2,3,4,5}: the False parts, copied and shuffled in InitQuiz | sure |
| `data_ov020_021addd0` | `gOv020_AnimationCounts` | {0,1}: loop limits for the two animation sets | sure |
| `data_ov020_021adf68` | `gOv020_BgFiles` | Six pointers to the background paths | sure |
| `data_ov020_021adf80` | `gOv020_QuizSteps` | Step functions, 0 at the end | sure |
| `data_ov020_021adf9c` | `gOv020_SpriteNcgrFiles` | Column 0 of the 2 x 4 table of sprite paths | sure |
| `data_ov020_021adfa0` | `gOv020_SpriteNclrFiles` | Column 1 | sure |
| `data_ov020_021adfa4` | `gOv020_SpriteNanrFiles` | Column 2: the animations. The old comments had columns 2 and 3 the wrong way round | sure |
| `data_ov020_021adfa8` | `gOv020_SpriteNcerFiles` | Column 3: the cells | sure |
| `data_ov020_021adfbc` | `gOv020_QuizFiles` | Eight pointers to the QUIZ_ paths | sure |
| `data_ov020_021ae03c` | `gOv020_LanguageMark` | The string "#", searched by MakeQuizPath | sure |
| `data_ov020_021ae040` | `gOv020_ResultNumberFormat` | The format for the number of a round on the result page | sure |
| `data_ov020_021ae060` | `gOv020_Allocator` | Set up by func_0207deb0 as {functions, heap, alignment}, the form of an NNS allocator | likely |
| `data_ov020_021ae070` | `gOv020_PaletteProxy` | 20 bytes, given to the palette loader | sure |
| `data_ov020_021ae084` | `gOv020_ImageProxy` | 36 bytes, given to the picture loader | sure |
| `data_ov020_021ae0a8` | `gOv020_Quiz` | 0xa54 bytes, cleared by InitQuiz; all state of the quiz | sure |
| `data_ov020_021adde0` | `gOv020_PathQuizNcgr` | A path string; named after its file | sure |
| `data_ov020_021addf4` | `gOv020_PathQuizNcer` | A path string; named after its file | sure |
| `data_ov020_021ade08` | `gOv020_PathQuizNclr` | A path string; named after its file | sure |
| `data_ov020_021ade1c` | `gOv020_Path4bg2` | A path string; named after its file | sure |
| `data_ov020_021ade30` | `gOv020_Path3bg2` | A path string; named after its file | sure |
| `data_ov020_021ade44` | `gOv020_PathBgUe` | A path string; named after its file | sure |
| `data_ov020_021ade58` | `gOv020_PathQuizNanr` | A path string; named after its file | sure |
| `data_ov020_021ade6c` | `gOv020_Path3bg1` | A path string; named after its file | sure |
| `data_ov020_021ade80` | `gOv020_Path4bg1` | A path string; named after its file | sure |
| `data_ov020_021ade94` | `gOv020_PathCursor` | A path string; named after its file | sure |
| `data_ov020_021adea8` | `gOv020_PathQuizUeNcgr` | A path string; named after its file | sure |
| `data_ov020_021adec0` | `gOv020_PathQuizUeNclr` | A path string; named after its file | sure |
| `data_ov020_021aded8` | `gOv020_PathQuizUeNanr` | A path string; named after its file | sure |
| `data_ov020_021adef0` | `gOv020_PathQuizUeNcer` | A path string; named after its file | sure |
| `data_ov020_021adf08` | `gOv020_PathIndx` | A path string; named after its file | sure |
| `data_ov020_021adf20` | `gOv020_PathExam` | A path string; named after its file | sure |
| `data_ov020_021adf38` | `gOv020_PathTrue0` | A path string; named after its file | sure |
| `data_ov020_021adf50` | `gOv020_PathTrue1` | A path string; named after its file | sure |
| `data_ov020_021adfdc` | `gOv020_PathFalse0` | A path string; named after its file | sure |
| `data_ov020_021adff4` | `gOv020_PathFalse1` | A path string; named after its file | sure |
| `data_ov020_021ae00c` | `gOv020_PathFalse2` | A path string; named after its file | sure |
| `data_ov020_021ae024` | `gOv020_PathFalse3` | A path string; named after its file | sure |

## Functions in main

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_020a6afc` | `Strcpy` | Byte copy up to and with the zero; returns dest | sure |
| `func_020a6a28` | `Strstr` | Returns the first place of the second string in the first, or 0 | sure |
| `func_0207e3bc` | `NNS_G2dGetAnimSequenceByIdx` | Bounds check on the bank count, then base + index * 16 | sure |
| `func_0207e638` | `NNS_G2dGetCellDataByIdx` | Bounds check, then the 8 or 16-byte entry by the bank attribute | sure |
| `func_0207fd60` | `NNS_G2dInitCellAnimation` | Stores the cell bank, resets the transform, sets the sequence | sure |
| `func_0207fce0` | `NNS_G2dSetCellAnimationSpeed` | Stores the speed of the animation control | sure |
| `func_0207fd28` | `NNS_G2dTickCellAnimation` | Advances the control by a number of frames | sure |
| `func_0207f85c` | `NNS_G2dInitImagePaletteProxy` | Resets a 20-byte palette proxy: its places to -1, "not loaded" | sure |
| `func_0207f884` | `NNS_G2dInitImageProxy` | Resets a 36-byte image proxy the same way | sure |
| `func_0207f934` | `NNS_G2dMakeCellToOams` | Cell + position + limit to a list of sprites; the argument order of the SDK | sure |
| `func_02009758` | `PlayerTitle_Unlock` | Sets bit n of a table; its numbers 0 to 43 fit game texts 0x76d + n, the titles of the player (16 "Study King" for ten right answers, 17 "Elite Duelist" for ten such quizzes) | sure |

Files that call or mention them (only the name changed):

| Function | Files |
|---|---|
| `Strcpy` | main: func_020a69d0.legacy; overlay000: func_ov000_021adfc4; overlay005: func_ov005_021abe5c.cpp; overlay010: func_ov010_021b403c, func_ov010_021b6814, ov010_screens.h; overlay015: func_ov015_021b3528.cpp; overlay020: Ov020_ExpandNameCodes, Ov020_MakeQuizPath, ov020_quiz |
| `Strstr` | overlay010: data_ov010_021b8c14, func_ov010_021b403c, ov010_screens.h; overlay015: func_ov015_021b3528.cpp; overlay020: Ov020_MakeQuizPath |
| `NNS_G2dGetAnimSequenceByIdx` | include/game: prototypes.h; main: func_0201f090; overlay010: func_ov010_021b3664, func_ov010_021b403c, func_ov010_021b6814, ov010_screens.h; overlay015: Ov015_InitScroller, func_ov015_021b3528.cpp; overlay018: func_ov018_021aa4a0; overlay020: ov020_quiz |
| `NNS_G2dGetCellDataByIdx` | include/game: prototypes.h; main: func_0207e594.legacy_sp3, func_0207fda4.legacy_sp3; overlay010: func_ov010_021b25f8, func_ov010_021b28f0, func_ov010_021b403c, func_ov010_021b6814, ov010_screens.h; overlay015: func_ov015_021b25f8, func_ov015_021b28f0, func_ov015_021b3528.cpp; overlay018: func_ov018_021aa4a0; overlay020: ov020_core.h, ov020_quiz; overlay022: data_ov022_021ab8e4, func_ov022_021aaa34 |
| `NNS_G2dInitCellAnimation` | main: func_0201f090; overlay010: func_ov010_021b3664, func_ov010_021b403c, func_ov010_021b6814, ov010_screens.h; overlay015: Ov015_InitScroller, func_ov015_021b3528.cpp; overlay018: func_ov018_021aa4a0; overlay020: ov020_quiz |
| `NNS_G2dSetCellAnimationSpeed` | include/game: prototypes.h; overlay010: func_ov010_021b3664, func_ov010_021b403c, func_ov010_021b6814, ov010_screens.h; overlay015: Ov015_InitScroller, func_ov015_021b3528.cpp; overlay018: func_ov018_021aa4a0; overlay020: ov020_quiz |
| `NNS_G2dTickCellAnimation` | include/game: prototypes.h; main: func_020299c4; overlay000: func_ov000_021acaf8, func_ov000_021ad49c, func_ov000_021ad540, func_ov000_021aed8c, ov000_core.h; overlay003: func_ov003_021cedf8; overlay004: func_ov004_021d1b08; overlay008: func_ov008_021abcdc, func_ov008_021ac7f0, func_ov008_021afa34; overlay010: func_ov010_021b3774, func_ov010_021b403c, func_ov010_021b6814, ov010_screens.h; overlay011: func_ov011_021cbb64, func_ov011_021cc194.sp1p2, func_ov011_021cc250, func_ov011_021cc27c.sp1p2, func_ov011_021cc344, func_ov011_021cc424, func_ov011_021cc5c4, func_ov011_021cc8bc, func_ov011_021cd0dc.sp1p2, ov011_core.h; overlay012: func_ov012_021c9da0; overlay015: func_ov015_021b3280, func_ov015_021b3528.cpp; overlay016: func_ov016_021b3498, func_ov016_021b509c; overlay017: func_ov017_021b3fa4; overlay018: func_ov018_021aa4a0; overlay019: func_ov019_021b3e38; overlay020: ov020_quiz |
| `NNS_G2dInitImagePaletteProxy` | include/game: prototypes.h; main: func_0201ef90; overlay000: func_ov000_021aca28, ov000_core.h; overlay010: func_ov010_021b2bf8; overlay015: Ov015_RegisterCallbacks; overlay018: func_ov018_021aa4a0; overlay020: ov020_quiz; overlay022: func_ov022_021aa758 |
| `NNS_G2dInitImageProxy` | include/game: prototypes.h; main: func_0201ef90; overlay000: func_ov000_021aca28, ov000_core.h; overlay010: func_ov010_021b2bf8; overlay015: Ov015_RegisterCallbacks; overlay018: func_ov018_021aa4a0; overlay020: ov020_quiz; overlay022: func_ov022_021aa758 |
| `NNS_G2dMakeCellToOams` | main: func_0201e964, func_0201eaa0.s; overlay005: func_ov005_021ab858; overlay010: func_ov010_021b2280, func_ov010_021b27d8, func_ov010_021b3774; overlay015: func_ov015_021b2280, func_ov015_021b27d8, func_ov015_021b3280; overlay018: func_ov018_021aa4a0, ov018_core.h; overlay020: ov020_quiz; overlay022: func_ov022_021aa6e0 |
| `PlayerTitle_Unlock` | main: func_02001540, func_0200a014.s, func_0201c498, func_0201c560, func_0201c5b4; overlay002: func_ov002_022b2048; overlay004: func_ov004_021ce4a8; overlay008: func_ov008_021aae04; overlay009: func_ov009_021aa5d8; overlay014: func_ov014_021b280c; overlay017: func_ov017_021b22ec; overlay020: ov020_quiz |

## Before and after

A comment that was wrong: the sprite cells are the dark pieces that cover the bar.

```c
/* The bar with the time that is left, in sixteen steps. */
int func_ov020_021ab81c(Sprites *s, SpriteEntry **out) {
    ...
        if (i == 0) kind = 4;

/* Covers the time bar from the right as the time runs out, in 16 pieces. */
int Ov020_AddTimeBar(SpriteManager *manager, Sprite **out) {
    ...
        if (i == 0) {
            cell = CELL_TIME_FIRST;
```

Numbers with a meaning; the sound names come from the game's `sound_data.sdat`.

```c
if (i == q->selected[q->round - 1]) func_02037208(0xbe, -1, 0, 1);

if (i == q->chosen[q->round - 1]) {
    func_02037208(SOUND_QUIZ_NO, -1, 0, 1);
}
```

Code written for the assembly that also matches in its plain form.

```c
case 0x63:
    a = ((p[4] - 0x30) * 0xA) + (((p[2] - 0x30) * 0x3E8) + ((p[3] - 0x30) * 0x64));
    b = p[5] - 0x30;
    func_0202b100(b + a);
    n = Strlen();

case 'c':
    tens = (in[4] - '0') * 10 + ((in[2] - '0') * 1000 + (in[3] - '0') * 100);
    ones = in[5] - '0';
    length = Strlen(func_0202b100(ones + tens));
```

## Left alone, and why

- `func_ov020_021ac4fc` (fades in) and `func_ov020_021ac71c` (runs the rounds): understood, but two
  lines of `tools/reference_baseline.txt` name them (for `src/overlay021/data_ov021_021ac8a0.c` and
  `data_ov021_021ac9e0.c`), and a changed line counts as growth. Those files name a function of
  overlay 20 where the original has data of overlay 21 at the same address; correcting them would
  remove both lines. No other symbol of overlay 20 has this problem.
- Eleven labels from `data_ov020_021ae0ac` on: places inside the quiz object.
- `Task_PostLocked` allocates memory, `Task_Invoke` and `Task_InvokeLocked` free it, and
  `Vram_GetBankBaseCD` returns the tiles of BG0 of the sub engine. These older names look wrong, but
  all regions use them; the quiz notes it.
- The other functions of main: their meaning is beside the declaration. Some are certain
  (`func_0208df0c` is `G2_GetBG1CharPtr`) but have too many callers.
- Not known: the `unk` members, music 0x1b, the groups that `func_02036590` fades out, and why
  questions 81 to 85 are never asked.
- USA and JPN.

A bug of the original, noted in the source: a round without an answer reads far beyond the table.

## What the pilot changed in the draft standard

- New: a form for data names; check older names and comments too; say what is known beside the
  declaration of a placeholder; leave symbols alone that the reference baseline names; `sizeof` is
  unsigned.
- Changed: regions are renamed in separate changes; only types that two files use go to a header;
  short locals of one kind may share a line; braces always.
- The examples moved here, to keep the standard on one page.
