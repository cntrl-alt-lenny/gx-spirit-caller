# Batches

One summary per batch of work and, for Checked batches, a review beside it. A new
batch is named `NN-short-slug`; older ones have other names.

- `<batch>.md` — the Worker's summary: Done, Checked, Not checked, Failed or
  blocked.
- `<batch>-review.md` — the Verifier's review, for Checked batches only.

A batch is finished when its branch is merged into the default branch.
See `docs/agents/FRAMEWORK.md` for how work runs.
