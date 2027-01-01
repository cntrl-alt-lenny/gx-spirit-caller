<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/logo-dark.png">
    <img src="assets/logo-light.png" alt="Yu-Gi-Oh! GX Spirit Caller logo" width="560">
  </picture>
</p>

<h1 align="center">GX Spirit Caller Decomp</h1>

<p align="center">
  <strong>A Nintendo DS game, turned back into C code that rebuilds it byte for byte.</strong>
</p>

<p align="center">
  <a href="#progress"><img src="https://img.shields.io/badge/ROMs_matched-3_of_3-7a4fd0?style=for-the-badge&labelColor=1f2429" alt="3 of 3 ROMs matched"></a>
  <a href="#progress"><img src="https://img.shields.io/badge/code_in_C-99%25-c43a8c?style=for-the-badge&labelColor=1f2429" alt="99% of the code is in C"></a>
  <a href="#progress"><img src="https://img.shields.io/badge/functions_named-99%25-d9a520?style=for-the-badge&labelColor=1f2429" alt="99% of the functions have a name"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/licence-MIT-5b6675?style=for-the-badge&labelColor=1f2429" alt="MIT licence"></a>
</p>

<p align="center">
  <a href="#progress">Progress</a> ·
  <a href="#look-inside">Look inside</a> ·
  <a href="#build-it">Build it</a> ·
  <a href="#contribute">Contribute</a> ·
  <a href="docs/overlays.md">Map of the game</a>
</p>

*Yu-Gi-Oh! GX Spirit Caller* shipped as machine code only. This project is the game as C source that compiles to
exactly the same bytes as the original. Every function matches, in all three versions.
AI models did most of the work, and a different model or a fresh session reviews each change.

## Progress

<p align="center">
  <img src="https://raw.githubusercontent.com/cntrl-alt-lenny/gx-spirit-caller/progress-visuals/assets/progress-combined.svg" alt="Decompilation progress for the European, USA and Japanese versions" width="760">
</p>

<div align="center">

| | Europe | USA | Japan |
|---|:---:|:---:|:---:|
| **ROM rebuilds byte for byte** | ✅ | ✅ | ✅ |
| **Code in C** | 99.3% | 99.3% | 99.3% |
| **Functions named** | 99.5% | 99.5% | 99.5% |
| **Initialised data in C** | 99.9% | 99.9% | 99.9% |

</div>

<sub>1 January 2027. The rest of the code is assembly because the original was written in assembly there; the rest of the data is original bytes.
The chart above updates itself. A match proves the bytes, not the names: those are our best reading of the code.</sub>

<p align="center">
  <img src="assets/game-map.svg" alt="What the game code is made of: the duel 45%, engine and libraries 29%, Wi-Fi and wireless 10%, decks and cards 6%, menus and the rest 6%, story and island 4%" width="760">
</p>

<details>
<summary><strong>Heatmaps</strong>: one cell for each file with code, and for code without a file, sized by bytes</summary>
<br>
<p align="center"><strong>Europe</strong><br><img src="https://raw.githubusercontent.com/cntrl-alt-lenny/gx-spirit-caller/progress-visuals/assets/progress-heatmap-eur.svg" alt="Heatmap of the European version" width="100%"></p>
<p align="center"><strong>USA</strong><br><img src="https://raw.githubusercontent.com/cntrl-alt-lenny/gx-spirit-caller/progress-visuals/assets/progress-heatmap-usa.svg" alt="Heatmap of the USA version" width="100%"></p>
<p align="center"><strong>Japan</strong><br><img src="https://raw.githubusercontent.com/cntrl-alt-lenny/gx-spirit-caller/progress-visuals/assets/progress-heatmap-jpn.svg" alt="Heatmap of the Japanese version" width="100%"></p>
</details>

## Look inside

To split back into its three Magnet Warriors, Valkyrion the Magna Warrior needs all three in the player's Graveyard.
This is its check for Alpha, as the game stores it:

```asm
ldr   r1, [pc, #68]     @ 0x1288
mov   r0, r4
bl    0x021c2f24
cmp   r0, #0
moveq r0, #0
popeq {r3, r4, r5, pc}
```

And this is [the same check in our C](src/overlay002/Ov002_CanActivateValkyrionTheMagnaWarrior.c):

```c
if (Ov002_CountInGraveByExactId(actingPlayer, ALPHA_THE_MAGNET_WARRIOR) == 0) {
    return 0;
}
```

More to explore:

<div align="center">

| Read this | To find out |
|---|---|
| 🧭 [A tour of the code](docs/code-tour.md) | How the program starts, where each subject lives, what to read first |
| ⚔️ [How a duel runs](docs/duel.md) | How turns, card effects and the computer's choices work |
| 🗺️ [What each part does](docs/overlays.md) | Where the island, the card shop and everything else live |
| 🐛 [Bugs in the original](docs/original-bugs.md) | What the code proves about each reported fault |
| 📝 [The quiz](src/overlay020/ov020_quiz.c) | How a whole screen of the game looks in one file |

</div>

## Build it

You need your own dump of the game: this repository contains no ROMs.
Set up once as [BUILD.md](BUILD.md#quick-start) explains, then:

```bash
python tools/configure.py eur   # or usa, jpn
ninja sha1                      # builds the ROM and compares it with yours
```

## Contribute

What is left is to make the code easier to read: a better name you can explain, a comment that says what a
function does, a structure in place of a raw offset. Small pull requests are welcome.
Start with the [tour of the code](docs/code-tour.md), [how to change it](BUILD.md#changing-the-code),
the [source style](docs/source-style.md) and the [review rules](AGENTS.md). For anything structural, open an issue first.

## Credits

Built with [ds-decomp](https://github.com/AetiasHax/ds-decomp), [objdiff](https://github.com/encounter/objdiff)
and [wibo](https://github.com/decompals/wibo), from the [dqix](https://github.com/StanHash/dqix) template.

Konami made the game. This is an unofficial fan project for education and research, not affiliated with Konami.
Our work is under the [MIT licence](LICENSE); some files contain text under [other terms](THIRD-PARTY.md).
