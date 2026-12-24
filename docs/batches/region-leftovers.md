# What is still assembly in USA and JPN

As of 23 December 2026. Sizes are per region, names those of USA and JPN. USA has 19,710 bytes left, JPN 19,700.
Code that is C only as an `asm` body, such as `OsCountZeroBits`, is not listed.
`tools/progress.py` counts about 2,300 bytes more: filler between functions.

## C in EUR, assembly here

| Function | Bytes | Region | Why |
|---|---|---|---|
| `func_ov004_021d9000` (`021d9134`) | 516 | both | Two registers are exchanged in 8 of 129 words (first row, picture offset). About 1,500 variants, helpers and sp1p2 did not change that. |
| `func_02045c64`, `func_0204f034`, `func_02045fec` | 892 + 472 + 360 | both | EUR's C needs `volatile` on ordinary memory. |
| `func_ov016_021b8608`, `func_02095f4c` | 472 + 32 | both | EUR's C is a known fake match. |
| `__sinit_ov011_021d3530` | 52 | both | Start-up code that the compiler writes for a C++ object. EUR has it as `asm` with an address as a number. |

## Calls into the BIOS

There is no C for `swi`. Where the address is a multiple of four, the call is an `asm` body in a C file; elsewhere a C file cannot
start. What is left lies at such addresses, which differ by region, so EUR has some of these calls as `asm` in C.

| Region | Left | Bytes | Of these, `asm` in C in EUR |
|---|---|---|---|
| USA | 11 | 48 | 6: `CpuFastSet`, `Halt`, `HuffUnCompReadByCallback`, `IntrWait`, `LZ77UnCompReadNormalWrite8bit`, `WaitByLoop` |
| JPN | 9 | 38 | 5: `CpuSet`, `Halt`, `HuffUnCompReadByCallback`, `LZ77UnCompReadNormalWrite8bit`, `WaitByLoop` |

The rest, assembly in EUR too: `IsDebugger`, `Mod` and `RLUnCompReadByCallbackWrite16bit` in both regions, `BitUnPack` and
`VBlankIntrWait` in USA, `Div` in JPN.

## Assembly in EUR too

| Functions | Bytes | Why |
|---|---|---|
| 27 arithmetic functions of the compiler's runtime, `020b1870` to `020b3b84` (`_dadd` to `_ddiv`) | 10,052 | Hand-written in the original. |
| Start: `02000950`, `020009fc`, `02000a78` | 524 | Hand-written: coprocessor, runs before the C code. |
| Threads and faults: `020907d8`, `02092184`, `020921f0`, `0209223c`, `02092da8`, `02092e30`, `02092ec0`, `02099ab4`, `02099af4` | 792 | Hand-written: status register, all registers saved or loaded at once. |
| Cache: `02092784`, `020927b0`, `020927e4`, `02092800`, `0209281c`, `02092858` | 216 | Hand-written: coprocessor. |
| Copying and unpacking: `02094410`, `02094500`, `02094688`, `020946dc`, `MI_Zero36B` | 690 | Hand-written: blocks of registers. |
| `02078e04`, `02090774` | 40 | Hand-written helper; jump written by the linker. |
| Fast memory: `OS_IrqHandler`, `OS_IrqHandler_ThreadSwitch`, `OSi_DoBoot`, `OSi_CpuClear32` | 660 | Hand-written: interrupts, restart. |
| Block step of SHA-1, `func_02099834` | 640 | Hand-written: its constants lie before the code and it loads five registers at once. |
| `MTX_RotY33_`, `MTX_RotZ33_` | 52 | Hand-written Thumb code. |
| `02080198`, `020813b0`, `0209048c`, `02091d44`, `02092a60`, `02092fc8`, `020947fc`, `0209aa80`, `0209d3f8`, `func_ov011_021caaf8` | 3,200 | Ordinary code, but no C is known that gives the same bytes (see `docs/ledger/attempts.tsv`). |
