# EUR four-function validation

## Done

The official main at 2a38c6789 groups three of the four functions into
larger C files. Only 02032724 still used inline assembly. a30581f07 brings
over the C99 source from dac642b2d unchanged. The field address keeps the
partial context live through the release call, as in 020326d4. No routing,
symbol, delink, baseline, proven-object or regional source changes.

## Checked

FastMatch resolved both objects for each function and scored 100.0% on
all five comparisons, both locally and upstream. Every linked ARM9 slice matched.
The first relocation count compares raw ELF tuples for the isolated local
source against the current delink, relative to the function. The next two
compare the official main object to its delink, first by ELF spelling,
then by the project checker with section ownership.

| EUR | Local commit | Main unit and offset | Bytes | Local raw | Main raw | Main checker |
|---|---|---|---:|---:|---:|---:|
| 02024024 | bb4359439 | 02023f7c +a8 | 124 | 4/4 | 3/4 | 4/4 |
| 020234f8 | ba11d8384 | 02023274 +284 | 124 | 4/4 | 3/4 | 4/4 |
| 02024574 | 7a4536b01 | 02024430 +144 | 116 | 3/3 | 2/3 | 3/3 |
| 02032724 | dac642b2d | 02032724 +0 | 36 | 1/1 | 1/1 | 1/1 |
| 020244e8 (PR 1670) | a7285f78e | 02024430 +b8 | 116 | 4/4 | 3/4 | 4/4 |

All four pool functions were recorded as shipped in 026b9b43a.
The grouped units own the pool headers. One ABS32 names .bss+0 at +74
(first two) or +6c (other pools). The original names the symbol at that
same address. The checker accepts each without an exception. PR 1670 is
redundant for code and baseline removal. It remains open. Standalone
sources also matched under both the historical sp3 and current sp4
routing for .legacy_sp3.c. 02032724 uses 2.0/sp1p5 throughout.

```text
python tools/fastmatch.py eur src/main/func_02032724.c --gap build/eur/delinks/src/main/func_02032724.o
[eur] func_02032724 (func_02032724.c, cc=2.0): 100.0%  OK  (resolved, 9 words, gap=build/eur/delinks/src/main/func_02032724.o)
FastMatch exit 0
02032724 build 02032724 36 9 words 100.0% raw 1/1 TU refs 1/1 ARM9 exact
strict exit 0
```

The same ranges on the unchanged main at 2a38c6789 also matched.

```text
[eur] func_02024024 (func_02023f7c.c, cc=2.0): 100.0%  OK  (resolved, 31 words, gap=build/eur/delinks/src/main/func_02023f7c.o)
FastMatch exit 0
[eur] func_020234f8 (func_02023274.c, cc=2.0): 100.0%  OK  (resolved, 31 words, gap=build/eur/delinks/src/main/func_02023274.o)
FastMatch exit 0
[eur] func_02024574 (func_02024430.c, cc=2.0): 100.0%  OK  (resolved, 29 words, gap=build/eur/delinks/src/main/func_02024430.o)
FastMatch exit 0
[eur] func_02032724 (func_02032724.c, cc=2.0): 100.0%  OK  (resolved, 9 words, gap=build/eur/delinks/src/main/func_02032724.o)
FastMatch exit 0
[eur] func_020244e8 (func_02024430.c, cc=2.0): 100.0%  OK  (resolved, 29 words, gap=build/eur/delinks/src/main/func_02024430.o)
FastMatch exit 0
```

The only 02032724 tuple is +14 PC24 func_02032e6c -8. Builds ran offline with
Wine 11.23 Staging, dsd 0.11.0, preinstalled compilers and Python 3.14.
Each configure used -w /usr/bin/wine. Individual logs and return codes
are in build/audit/results. Each region passed ninja -j6 sha1, cmp of
the ROM and ARM9 against the dump, references and fake-match checks.
Invariants return 1 for warnings. All three reports match the unmodified
main reports byte for byte.

```text
eur-ninja exit 0
eur SHA1 PASS
eur-compare exit 0
eur-refs exit 0
eur-fake exit 0
eur-invariants exit 1
Found 15090 issue(s): 0 error(s), 15090 warning(s).
eur done
usa-ninja exit 0
usa SHA1 PASS
usa-compare exit 0
usa-refs exit 0
usa-fake exit 0
usa-invariants exit 1
Found 12759 issue(s): 0 error(s), 12759 warning(s).
usa done
jpn-ninja exit 0
jpn SHA1 PASS
jpn-compare exit 0
jpn-refs exit 0
jpn-fake exit 0
jpn-invariants exit 1
Found 12759 issue(s): 0 error(s), 12759 warning(s).
jpn done
1da50df7c210fae96dc69b3825554b9ce13b4f75  gx-spirit-caller_eur.nds
9e53dcc74d8a9db4de6b655d62a1da6f5e9c2a83  gx-spirit-caller_usa.nds
761fbfc62f4fe74f867e973a5eda91b8e86424f6  gx-spirit-caller_jpn.nds
check_references: eur, usa, jpn: 35950 units compared; missing-reloc 5103, extra-reloc 0, wrong-target 194 (baseline entries 5297)
check_references: OK
[references] exit 0
check_fake_matches: OK
[fake-matches] exit 0
```

The following gate output covers the test phase.

```text
python tools/gate3.py --scope tests --invariants --log build/audit/results/tests.log
1439 passed, 14 skipped, 236 subtests passed in 11.94s
==================== GATE PASS ====================
gate3: GATE EXIT 0
unittest exit 0
Ran 1453 tests in 9.847s
OK (skipped=14)
ruff exit 0
All checks passed!
```

The ledger and batch checks also passed.

```text
ledger exit 0
{
  "rows": 22627,
  "errors": 0,
framework exit 0
0 error(s), 17 warning(s)
duplicates exit 0
check_delink_dupes: OK (81 delinks.txt, no duplicate .text addresses)
growth exit 0
check_baseline_growth: OK
pytest exit 0
1439 passed, 14 skipped, 236 subtests passed in 10.02s
unittest exit 0
Ran 1453 tests in 10.034s
OK (skipped=14)
ruff exit 0
All checks passed!
```

## Failed or blocked

Four earlier C forms scored 66.7% at 02032724. They changed the base
calculation and field accesses at +04, +08 and +1c. Keeping the slot
address restored all three. No ROM difference remains.

## Not checked

The stock all-region gate does not pass Wine through to configure on
Linux. The regional commands and combined checks ran explicitly.
No independent review, push, PR update or merge.
