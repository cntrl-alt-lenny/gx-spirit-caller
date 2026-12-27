<p align="center">
  <img src="assets/github-banner.png" alt="GX Spirit Caller decomp banner" width="100%">
</p>

<h1 align="center">GX Spirit Caller Decomp</h1>

<p align="center">
  <img src="https://img.shields.io/badge/ninja%20sha1-PASS%20%C3%97%203-brightgreen" alt="ninja sha1 passes for EUR/USA/JPN">
  <img src="https://img.shields.io/badge/modules-27%2F27%20%C3%97%203-brightgreen" alt="27/27 modules across 3 regions">
  <img src="https://img.shields.io/badge/license-MIT-blue" alt="MIT License">
</p>

A matching decompilation of *Yu-Gi-Oh! GX Spirit Caller* for Nintendo DS.
We rewrite the game in C so it rebuilds byte for byte. AI tools do most of the work.
We use [dsd](https://github.com/AetiasHax/ds-decomp) to take the game apart and
[objdiff](https://github.com/encounter/objdiff) to compare each compiled function
with the original. A different AI model, or a fresh session, reviews the code and the evidence for names.
A function can match exactly and still be hard to read.

## Progress

<p align="center">
  <img src="https://raw.githubusercontent.com/cntrl-alt-lenny/gx-spirit-caller/progress-visuals/assets/progress-combined.svg" alt="Decompilation progress by region" width="660">
</p>

**European version (EUR), 27 Dec 2026** (source at `620d8eb93`).
Run `python tools/progress.py --version eur` for code coverage or
`python tools/progress.py --version eur --functions` for both function counts.

| Measure | What it tells us |
|---|---|
| **99.18%** Natural-C | Share of code bytes (`.text`) in C/C++ files without assembly. It tells us nothing about names. |
| **9,254 of 11,019** functions named | Symbols without an address in the name. The count can't verify names. |
| **5,484** of those | The scan found no address names, `arg0`-style placeholders or assembly in these C/C++ definitions. A rough guide to readability. |

**3 of 3 ROMs** (EUR, USA, JPN) matched with `ninja sha1` in the [27 Dec 2026 build](docs/batches/factory-1224-duel.md#checked)
(`620d8eb93`). Matches include assembly. CI refreshes the charts from source and `delinks.txt` without building ROMs.

<details>
<summary>Heatmaps by region (one cell per source unit, sized by bytes and coloured by match)</summary>
<br>
<p align="center"><strong>EUR</strong><br><img src="https://raw.githubusercontent.com/cntrl-alt-lenny/gx-spirit-caller/progress-visuals/assets/progress-heatmap-eur.svg" alt="EUR heatmap" width="100%"></p>
<p align="center"><strong>USA</strong><br><img src="https://raw.githubusercontent.com/cntrl-alt-lenny/gx-spirit-caller/progress-visuals/assets/progress-heatmap-usa.svg" alt="USA heatmap" width="100%"></p>
<p align="center"><strong>JPN</strong><br><img src="https://raw.githubusercontent.com/cntrl-alt-lenny/gx-spirit-caller/progress-visuals/assets/progress-heatmap-jpn.svg" alt="JPN heatmap" width="100%"></p>
</details>

## Read the code

- [Count possible attack targets](src/overlay002/Ov002_CountAttackTargets.c)
- [Split a friend code into three groups](src/overlay004/Ov004_SplitFriendCode.c)
- [Decide which tutorials show NEW](src/overlay010/ov010_tutorial.c#L383-L415)
- [Find the quiz answer the player touched](src/overlay020/ov020_quiz.c#L449-L479)

[Map of the game and its overlays](docs/overlays.md)

## Build

Supply your own clean dump. We distribute no ROMs or tool binaries.

```bash
python tools/configure.py eur  # eur (AYXP), usa (AYXE) or jpn (AYXJ)
ninja sha1
```

See [setup and tool sources](BUILD.md), [source style](docs/source-style.md)
and [contributor rules](AGENTS.md).

## Contributing

Small pull requests welcome. Start with one match or a name you can explain.
Read the [matching workflow](BUILD.md#matching-workflow) and [review rules](AGENTS.md).
Open an issue first for structural changes.

## Credits

- [ds-decomp](https://github.com/AetiasHax/ds-decomp) — the dsd toolchain · [dqix](https://github.com/StanHash/dqix) — repo template · [objdiff](https://github.com/encounter/objdiff) — per-function diffing · [wibo](https://github.com/decompals/wibo) — Linux PE loader
- Konami made the game; this project is for education and research. Our work is under the [MIT licence](LICENSE).
- Some files contain text by others under its own terms: see [THIRD-PARTY.md](THIRD-PARTY.md).
