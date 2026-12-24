# Shared headers for library functions (EUR)

Branches `brain/1223-headers2` and `brain/1223-callers`, 23 December 2026. No function was newly matched. Each
touched object has the same bytes, relocations and symbols as before; only debug entries and the compiler's running
numbers for nameless constants differ.

## Result

43 new headers declare 227 library functions, one declaration each: those that our files declared most often (about
four times or more).

| | Number |
|---|---:|
| Declarations of these functions before, in sources and shared headers | 3,930 |
| Replaced by an include | 3,729 (95 %) |
| Kept after a test | 193, of which 109 are the real cause |
| Not tried | 43 |

All others are in [`docs/ledger/library-declarations-kept.tsv`](../ledger/library-declarations-kept.tsv). `cause`: the
function needs its own declaration there. `follows`: it stays because of another one in the same file. `not tried`:
mostly lines that declare several functions, and `func_0201f0f4.c`. Most of these are not in the 3,930.

| Folder | Contents |
|---|---|
| `libs/nitro/include/nitro/` | SDK (OS, MI, GX, G2, G3, FS, SND, WM and others) and the Wi-Fi library |
| `libs/nitro/include/nnsys/` | NitroSystem |
| `libs/runtime/include/runtime/` | C library |

`scene2d.h`, `prototypes.h`, `ov013_core.h`, `ov021_core.h` and the headers of overlays 4, 6 and 10 now include these
headers and declare none of the functions themselves.

## How it was done

1. Most declarations come from our own matched definition. Where that is assembly, or says less than the code does,
   the code decides. None is copied from a public project.
2. A script replaced the local declarations file by file, compiled each file with its own command and compared the
   object. If anything differed, it tried each header alone and kept the old lines for those that failed.
3. Each remaining declaration was then tested alone, to find the real cause.

## Choices

- **Plain C types.** `u32` is `unsigned long` in `nitro/types.h` and `unsigned int` in `game/types.h`; the compiler
  refuses both in one file. The new headers therefore use neither.
- **`void *` for objects.** Our files do not share those types yet. When a type is shared, change the header.
- **`unsigned short *` for the maps** (`G2_GetBG0ScrPtr` and its kind): a map has 16-bit entries. 29 files count in
  bytes and now say so with a `(char *)`.
- **Open parameter lists** for the function passed to `OS_CreateThread` and `OS_SetIrqFunction`: our functions there
  differ in their parameters.

## Faults corrected

- 56 declarations named the destination first for `Copy32`, `MIi_CpuCopy16`, `MI_DmaCopy16` and `MI_DmaCopy32`, three
  for `Fill32`. The code takes the source or the value first.
- `func_0208bfa8`, `func_0206afb8`, `CPSi_SocConsumeRaw` and `update_digest` left out arguments that were still in
  their registers. They pass them now.
- 33 callers passed the wrong number of arguments; 21 used a return value that does not exist. All match in the right
  form. `DWCi_Acc_GetFlag_DataType`, `func_0209bfd4`, `func_02052c58` and `func_02052c38` had the same fault.
- `PXI_Init` takes nothing, and `OS_SpinWait` takes an unsigned number.
- `func_0202adf8` returns nothing, but two callers only match if it is declared `int`. It stays an `int`, with a note.

## Still to look at

- Calls that do not fit: [`call-mismatches.md`](call-mismatches.md).
- About 1,200 library functions that are declared in one to three places, or whose arguments are not clear.
- USA and JPN: they get the includes with `region_sync.py`. Neither region was built.
