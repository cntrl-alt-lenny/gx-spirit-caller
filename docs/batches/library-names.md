# Library names from public projects (EUR)

Branch `brain/1223-library-names`, 23 December 2026. Names only: no code and no type changed.
Full table: [`docs/ledger/library-names.tsv`](../ledger/library-names.tsv).

## Result

Research found 1,562 functions whose code equals that of a public project other than mkds.
**1,402 names are imported (238,018 bytes of code), 160 are refused.**

| Commit group | Names |
|---|---:|
| Standard C library, arithmetic, start-up | 92 |
| SDK graphics and maths (FX, MTX, VEC, GX, G2, G3) | 116 |
| SDK system and memory (OS, MI, DC, IC) | 148 |
| SDK sound (SND) | 57 |
| SDK files and devices (FS, CARD, CTRDG, PXI, PM, RTC, TP, DGT, MATH, STD) | 180 |
| SDK wireless (WM, MB) | 81 |
| NitroSystem (NNS) | 314 |
| Wi-Fi library (DWC, SOC, CPS, SSL, WCM) | 414 |

USA and JPN are unchanged. They follow with `region_sync.py`.

## Sources

Names are taken as facts. No code was copied.

| Project | Commit | Licence |
|---|---|---|
| [pokediamond](https://github.com/pret/pokediamond) | `b623abef1b` | none |
| [st](https://github.com/zeldaret/st) | `1ef177200a` | CC0 |
| [khdays](https://github.com/Yokimitsuro/khdays-decomp) | `93535afd7c` | CC0 |
| [Sonic Rush](https://github.com/Wangblows2000/Sonic-Rush-Decomp) | `127341e48a` | none |
| [fossil-fighters](https://github.com/Sojews/fossil-fighters-decomp) | `79214e0478` | CC0 |
| [DQIV](https://github.com/GoldieLeGenie/DQIV-DECOMP) | `ab3676c6e3` | none |
| [mkds](https://github.com/RonyxDumb/mkds) | `4837cbcc00` | MIT; only as a second voice, never alone |

Nothing rests on `ntrtwl`. mkds says that it partly follows lists from there, so a name that only mkds has is left out.

## How a name was proven

1. **Equal code.** The project's function, built with our compilers, has the same bytes once addresses are masked.
2. **A second proof.** It stands in the source order of its library file, or its calls fit, or it shares data with a
   function that is already known.
3. **A test for doubt.** A script listed every library function with the same masked code and removed those whose order,
   calls or data did not fit, until nothing changed. A name passed only if no other name was left. Ten kept two choices
   in pokediamond alone (nine `GX_LoadBG…` and `GXS_LoadBG…`, `NNS_SndPlayerSetTrackPitch`); a second project's order
   and their own calls decided those.

1,329 names have fitting calls or shared data. The other 73 rest on equal code and order alone; the weakest are the 19 of
those that a single project knows. I read 40 random names against the code (32 in full, 8 long ones by calls and data):
all fit. A look at the calls of short functions found one more wrong name, `strnicmp`.

## Errors in the research list

Thirteen names were wrong (0.8 %). Those functions stay placeholders, except `SOC_GetHostByName`, which its code proves.
A blind review found the last two.

| Function | The list says | The code shows |
|---|---|---|
| `func_0208bf8c` / `func_0208bfa8` | `FX_Div` / `FX_Inv` | the other way round |
| `func_0208f284` | `GXS_BeginLoadBGExtPltt` | `GXS_BeginLoadOBJExtPltt` |
| `func_0208f2a8` | `GXS_EndLoadOBJExtPltt` | `GXS_EndLoadBGExtPltt` |
| `func_0208f368` | `GXS_BeginLoadOBJExtPltt` | `GXS_BeginLoadBGExtPltt` |
| `func_020931e8` | `OS_GetTickLo` | `OS_IsTickAvailable`: it reads a flag in memory |
| `func_020954d4` / `func_02095514` | `SND_CountFreeCommand` / `SND_CountReservedCommand` | the other way round |
| `func_0209a92c` / `func_0209b014` | `PMi_SetLED` / `PM_GetLEDPattern` | the other way round |
| `func_020b1958` | `strnicmp` | it only jumps to `stricmp` and has no length |
| `func_0206ebe8` | `SOC_GetHostByAddr` | `SOC_GetHostByName`: it resolves a string and copies it as the name |
| `func_0207c570` | `WcmGetLastApList` | it returns the oldest entry; only mkds has a fitting name |

## Refused

| Reason | Functions |
|---|---:|
| Has this name here already | 67 |
| Has another real name here (list below) | 23 |
| Named in `tools/reference_baseline.txt` (list below) | 20 |
| A `libs/` file that USA and JPN also build names it | 13 |
| Wrong in the list (above, with `strnicmp`) | 12 |
| Equal code twice, and nothing tells the two apart | 6 |
| Under 0x20 bytes, code shared by several library functions, only order as proof | 6 |
| The projects disagree | 4 |
| The other projects name another function; the fitting name is from mkds alone | 4 |
| The name is taken here (`OsCountZeroBits`), or its file name is (`strlen.c` beside `Strlen.c` on Windows) | 2 |
| Made up by the project (`OS_YieldThread__`), or one letter (`R`) | 2 |
| Its file is named in `tools/fake_match_baseline.txt` (`func_02096040`, `SND_GetFirstInstDataPos`) | 1 |

Each function and its reason is in the table file. The 13 in shared `libs/` files need all three regions renamed together.

**Named differently here**, for a later decision:

| Ours | The library's | Ours | The library's |
|---|---|---|---|
| `Entry` | `_start` | `OS_DefaultIrqHandler` | `OS_IrqDummy` |
| `OsCountZeroBits` | `WcmCountLeadingZero` | `OS_DisableIrq` | `OS_DisableInterrupts` |
| `SetPackedField9C` | `NNS_G3dGlbPolygonAttr` | `OS_RestoreIrq` | `OS_RestoreInterrupts` |
| `Vram_GetBankBaseE` | `G2S_GetBG1CharPtr` | `Fill32` | `MIi_CpuClear32` |
| `Vram_GetBankBaseCD` | `G2S_GetBG0CharPtr` | `Copy32` | `MIi_CpuCopy32` |
| `OSi_IrqHandlerTimer0` to `3` | `OSi_IrqTimer0` to `3` | `FS_StopOverlay` | `FS_UnloadOverlayImage` |
| `OSi_IrqHandlerDma0` to `3` | `OSi_IrqDma0` to `3` | `Strlen` | `STD_GetStringLength` |
| `OSi_PostIrqEvent` | `OSi_IrqCallback` | `Strchr` | `strchr` |
| `FindU16InArray` | `wmemchr` | | |

**The 30 names that touch the reference baseline**, all left out because a rename there counts as baseline growth:

| Why | Functions |
|---|---|
| Baseline only (20) | `func_020447d8` checkAp, `func_0206eea0` SOC_Bind, `func_0206eecc` SOC_Socket, `func_0207f4e8` CpuLoadOAMMain_, `func_0207f4f8` CpuLoadOAMSub_, `func_0208428c` NNSi_G3dFuncSbc_SHP_InternalDefault, `func_020843e0` NNSi_G3dFuncSbc_MAT_InternalDefault, `func_0209085c` OS_UnLockCartridge, `func_020909b0` OS_UnlockCartridge, `func_02091768` OS_Sleep, `func_02096794` FSi_OpenFileDirectCommand, `func_020967bc` FSi_OpenFileFastCommand, `func_02096848` FSi_GetPathCommand, `func_02096c08` FSi_FindPathCommand, `func_02096e24` FSi_ReadDirCommand, `func_02096f64` FSi_SeekDirCommand, `func_02097004` FSi_WriteFileCommand, `func_0209703c` FSi_ReadFileCommand, `func_020b41f8` \_\_read_console, `func_020b4248` \_\_write_console |
| Refused for another reason too (3) | `OSi_PostIrqEvent` OSi_IrqCallback, `func_0209678c` FSi_CloseFileCommand, `func_020b427c` \_\_close_console |
| From mkds alone, so not among the 1,562 (7) | `func_0203e8b8` SearchAround, `func_0203e95c` SearchStart (USA and JPN lines only), `func_02060a3c` ProcessGetPid, `func_02080280` NNS_G2dArrangeOBJ1D, `func_ov004_021dbf30` FreeSocketMemory, `func_ov004_021dbf48` AllocSocketMemory, `func_ov004_021de280` EssidSleepWrapper |

## Spelling and suffixes

Spelling: pokediamond first, then st, then the majority. Two library files can hold local functions of one name, but our
symbols must be unique, so these carry a suffix:

| Name | Suffixes | From |
|---|---|---|
| `AllocFromHead`, `AllocFromTail` | `_expheap`, `_frmheap` | source file, as in Sonic Rush |
| `BeginSleep`, `EndSleep` | `_nns_snd_main`, `_stream` | source file, as in Sonic Rush |
| `AlarmCallback` | `_stream`, `_capture` | source file, as in Sonic Rush |
| Six number and format helpers, such as `long2str` | `__wide` | pokediamond |
| `get48bits` | `_2` | pokediamond |

## Checks of the change itself

- All 3,763 EUR files that use a renamed function, directly or through a header, were compiled before and after with the
  build's own commands. Loaded bytes, all 30,445 relocations (by target address) and defined symbols are equal. As a
  control, two names swapped on purpose made 51 files fail.
- The changed files are the old text with only names swapped, except one comment in `nitro/os_message.h`: USA and JPN
  have another function at the address it named.

Older batch, round and review records, the attempts ledger and examples in tools and tests keep the old names; the table
translates them.
