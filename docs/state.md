# State

The owner's standing decisions, what is deliberately parked, and pointers.
Read it in a minute. It holds **no live state**: what is in flight, merged or
failing comes from `python3 tools/fw.py status` and git, every session. Its
word budget is checked by `tools/fw.py check`.

## Where we are

The aim is a lean "matching factory": a script, not people, drives the
matching of functions to C, and the byte-identical rebuild of all three ROMs
(EUR, USA, JPN) is the reviewer. Work runs as batches, as
[`AGENTS.md`](../AGENTS.md) describes.

The redesign of September 2026 was planned as five rounds: framework,
housekeeping, checker, one source tree for all regions, factory. That plan is
history ([`docs/rounds/`](rounds/)). The single source tree was not built: EUR is
the source, and `tools/region_sync.py` carries it to `src/usa/` and `src/jpn/`.

## Light-workflow trial (owner decision, 2026-10-06)

From 2026-10-06 to 2026-10-20, matching runs as batches (one Worker, a
Verifier at the batch boundary, one approval per batch) under the override in
`AGENTS.md`, aiming at verified progress with less owner coordination. The
factory rounds wait meanwhile. Evaluated at the end on:

1. **Verified progress:** newly matched EUR functions and natural-C bytes, by
   `python tools/progress.py --version eur` at the trial-start anchor and at
   the end. It counts `.text` from `delinks.txt` (not objdiff-verified), so
   each batch also lists its functions; only merged, gate-passed work counts.
2. **Owner burden:** prompts the owner relayed, per batch and per matched
   function, counted by Brain.
3. **Safety:** no merged batch without a passing three-region gate and
   review; no lost match, symbol or baseline entry.
4. **Failures kept:** every attempted but unshipped function has a ledger row.

The trial is over and its workflow is now the framework's default. Measures and
result: [the scorecard](batches/trial-2026-10-scorecard.md).

## Owner decisions (2026-09-23)

1. **A script drives the matching; the ROM rebuild is the reviewer.** A
   byte-identical rebuild of three ROMs is a check no report can fake.
2. **The project's state is the code, the attempts ledger and one computed
   progress number.** STATE-LOG, the dispatch log, the queue essays, the
   generated state table and dashboard, the briefs index, the report inbox and
   the Dev Hub log are retired: hand-kept records went stale (two rounds ran
   unrecorded).
3. **Housekeeping is aggressive.** The research corpus, old logs and unused
   tools and tests go to a git tag and out of `main`, because the tag keeps
   everything retrievable and agents then read less.
4. **Roles are Brain, one executor (Worker) and Verifier.** The
   Decomper/Scaffolder lanes belonged to the retired process.
5. **The factory runs on the owner's Windows 11 desktop.** Its usage cap is set
   after a one-week pilot measures the cost per match, because that cost is
   unknown until measured.
6. **The merge rule stays `owner-approves`.** Once the factory runs, the owner
   approves one batch merge a day, not one per function, because per-function
   approval cannot scale to a factory.

## Parked, and why

- **Some USA and JPN data is not in C yet** although EUR's is, such as the table
  `gOv000_BackButtonDraws`. The code percentage does not count data.
- **Rewriting history to scrub `.wine-lane` blobs was declined:** it changes
  every commit hash for about 74 MB. Revive only between rounds, both machines
  synced, with citations remapped.
- **Wider-than-2-way concurrent linking through `wine_link_lock.py`** was never
  tested; only the link step serializes.
- **decomp.dev CI** was closed; it needed a private image only the owner could
  build.
- **Retired hook stays retired:** `docs/agents/framework.json` still lists
  `.githooks/pre-push` as a seed and `"hooks": true` (framework issue 25), but
  the 3.1.0 adopter reports the file `gone` and does not re-create it. The stale
  manifest entry is framework feedback, not ours to edit.
- **Checker rounds 007 and 008** stopped without a production change. Brain's
  review and a draft round 009 are on the round 008 branches, kept on GitHub.

## Pointers

- Rules, roles and evidence: [`AGENTS.md`](../AGENTS.md); batch summaries in
  [`docs/batches/`](batches/).
- Build, toolchain and how to match a function: [`BUILD.md`](../BUILD.md);
  compiler quirks: [`docs/compiler-quirks.md`](compiler-quirks.md).
- The attempts ledger is [`docs/ledger/attempts.tsv`](ledger/attempts.tsv),
  checked by `tools/validate_attempts.py`.
- Everything retired lives at the git tag `archive/pre-redesign-2026-09-23`.

## Historical anchors

- 2026-09-23: the tag `archive/pre-redesign-2026-09-23` points at
  `5ad1a7a2a9733b191d5c838a36593d429bd7a841`, `main` before the redesign.
- 2026-09-23, pilot baseline: the one-week pilot is measured against the EUR
  natural-C gain from 16.79% (400,530 B) at `555c2aeac`, the last `main` commit
  of 19 August, to 17.38% (414,738 B) at `722d7b385`, the last of 1 September.
- 2026-10-06, trial start: unchanged at `5a660035d`.
