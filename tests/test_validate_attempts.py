from __future__ import annotations

import re
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import validate_attempts  # noqa: E402


def _row(**overrides: str) -> dict:
    row = {
        "addr": "0x02000010",
        "module": "main",
        "text_size": "24",
        "tier": "default",
        "shape": "guard-chain",
        "result": "parked",
        "match_pct": "75",
        "park_class": "reg-alloc",
        "brief": "brief-test",
    }
    row.update(overrides)
    return row


def _audit(row: dict) -> validate_attempts.Audit:
    return validate_attempts.audit_rows(
        [row], modules={"main"}, sizes={("main", "0x02000010"): 24}
    )


def _assert_c_lever_exemption_shape(report: validate_attempts.Audit) -> None:
    assert report.shipped_with_c_lever
    print(f"shipped C-lever rows: {len(report.shipped_with_c_lever)}")
    c_lever = re.compile(r"C-\d+[a-z]?\Z", re.IGNORECASE)
    for row in report.shipped_with_c_lever:
        assert row["result"].strip().lower() == "shipped"
        assert float(row["match_pct"]) == 100
        assert c_lever.fullmatch(row["park_class"].strip())


def _assert_ship_flip_shape(flips: list[dict]) -> None:
    assert flips
    assert all(
        set(flip) == {"module", "addr"}
        and isinstance(flip["module"], str)
        and flip["module"]
        and re.fullmatch(r"0x[0-9a-f]{8}", flip["addr"], re.IGNORECASE)
        for flip in flips
    )
    print(f"cm-main-tier-sweep-7 ship flips: {len(flips)}")


# Split into two classes rather than one: tests/test_live_cardinality_guard.py
# treats a whole class as "live" (real repo-state) the moment ANY method's
# source contains a marker like `audit_file(`, and then requires every
# sibling method's `len(x) == <int>` assertions to justify themselves against
# live data. Mixing the synthetic-row tests below into the same class as the
# committed-ledger tests would make the guard flag their literal-count
# assertions as false positives -- they build fully synthetic rows via
# `_row`/`_audit` and never touch live data. Keep the live/synthetic
# distinction as two classes so the guard's per-test granularity holds.
class TestValidateAttemptsSynthetic(unittest.TestCase):
    def test_contradiction_families_are_detected(self) -> None:
        assert _audit(_row(result="not-attempted", match_pct="0")).not_attempted_with_measured_pct
        assert _audit(_row(result="shipped", match_pct="99")).shipped_below_100
        assert _audit(_row(result="parked", match_pct="100")).parked_at_100

    def test_new_legitimate_c_lever_ship_stays_green(self) -> None:
        report = _audit(_row(result="shipped", match_pct="100", park_class="C-99"))
        assert len(report.shipped_with_c_lever) == 1
        assert not report.error_count

    def test_empty_c_lever_exemption_list_fails_loudly(self) -> None:
        # Stdlib-only: the `unittest` CI job installs no third-party packages, so a
        # `pytest.raises` here fails the whole module at import time (ModuleNotFoundError).
        try:
            _assert_c_lever_exemption_shape(validate_attempts.Audit())
        except AssertionError:
            return
        raise AssertionError(
            "an empty shipped_with_c_lever set must fail loudly, not pass vacuously"
        )

    def test_module_and_text_size_ground_truth_are_checked(self) -> None:
        invalid = _audit(_row(module="overlay999"))
        assert invalid.invalid_modules
        wrong_size = _audit(_row(text_size="28"))
        assert wrong_size.text_size_mismatches

    def test_parked_rows_keep_the_size_of_a_listed_merged_piece(self) -> None:
        sizes = {("main", "0x02000010"): 24}

        def audit(row: dict, merged: set) -> validate_attempts.Audit:
            return validate_attempts.audit_rows(
                [row], modules={"main"}, sizes=sizes, merged=merged
            )

        head = _row(text_size="20")
        tail = _row(addr="0x02000024", text_size="4")
        merged = {("main", "0x02000010", 20), ("main", "0x02000024", 4)}
        for row in (head, tail):
            assert audit(row, set()).text_size_mismatches
            assert not audit(row, merged).text_size_mismatches
        assert audit(_row(text_size="16"), merged).text_size_mismatches
        shipped = _row(text_size="20", result="shipped", match_pct="100", park_class="")
        assert audit(shipped, merged).text_size_mismatches

    def test_merged_pieces_must_tile_their_function(self) -> None:
        sizes = {("main", "0x02000010"): 24}
        header = "module\taddr\ttext_size\tmerged_into\n"
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            assert validate_attempts._merged_pieces(root, sizes) == set()
            table = root / validate_attempts.MERGED
            table.parent.mkdir(parents=True)

            def pieces(*parts: tuple[int, int], into: str = "0x02000010") -> set:
                rows = "".join(f"main\t{a:#010x}\t{n}\t{into}\n" for a, n in parts)
                table.write_text(header + rows, encoding="utf-8")
                return validate_attempts._merged_pieces(root, sizes)

            head, tail = (0x02000010, 20), (0x02000024, 4)
            expected = {("main", "0x02000010", 20), ("main", "0x02000024", 4)}
            assert pieces(head, tail) == expected
            assert pieces(tail, head) == expected
            bad_tables = {
                "tail missing": [head],
                "head missing": [tail],
                "whole function": [(0x02000010, 24)],
                "gap": [(0x02000010, 16), tail],
                "overlap": [head, (0x02000020, 8)],
                "past the end": [head, (0x02000024, 8)],
                "before the start": [(0x0200000C, 4), head, tail],
                "extra piece inside": [head, tail, (0x02000014, 8)],
                "empty piece": [head, (0x02000024, 0), tail],
            }
            for name, parts in bad_tables.items():
                with self.subTest(name), self.assertRaises(ValueError):
                    pieces(*parts)
            with self.assertRaises(ValueError):
                pieces(head, tail, into="0x02000030")

    def test_unit_with_several_functions_gives_each_its_own_size(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            arm9 = Path(tmp) / "config/eur/arm9"
            arm9.mkdir(parents=True)
            (arm9 / "delinks.txt").write_text(
                "    .text start:0x02000000 end:0x02000100 kind:code align:32\n\n"
                "src/main/func_02000010.c:\n    complete\n"
                "    .text start:0x02000010 end:0x02000050\n\n"
                "src/main/func_02000050.c:\n    complete\n"
                "    .text start:0x02000050 end:0x02000060\n",
                encoding="utf-8",
            )
            (arm9 / "symbols.txt").write_text(
                "func_02000010 kind:function(arm,size=0x18) addr:0x02000010\n"
                "Named_Second kind:function(arm,size=0x28) addr:0x02000028\n"
                "func_02000050 kind:function(arm,size=0x10) addr:0x02000050\n"
                "data_02000100 kind:bss addr:0x02000100\n",
                encoding="utf-8",
            )
            _modules, sizes = validate_attempts._ground_truth(Path(tmp))
        assert sizes == {
            ("main", "0x02000010"): 0x18,
            ("main", "0x02000028"): 0x28,
            ("main", "0x02000050"): 0x10,
        }

    def test_cpp_unit_counts_like_a_c_unit(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            arm9 = Path(tmp) / "config/eur/arm9"
            arm9.mkdir(parents=True)
            (arm9 / "delinks.txt").write_text(
                "    .text start:0x02000000 end:0x02000100 kind:code align:32\n\n"
                "src/main/func_02000010.cpp:\n    complete\n"
                "    .text start:0x02000010 end:0x02000050\n",
                encoding="utf-8",
            )
            (arm9 / "symbols.txt").write_text(
                "func_02000010 kind:function(arm,size=0x40) addr:0x02000010\n",
                encoding="utf-8",
            )
            _modules, sizes = validate_attempts._ground_truth(Path(tmp))
        assert sizes == {("main", "0x02000010"): 0x40}

    def test_attempts_accepts_blank_or_integer_and_rejects_other_values(self) -> None:
        assert not _audit(_row(attempts="")).schema_errors
        assert not _audit(_row(attempts="3")).schema_errors
        assert _audit(_row(attempts="not-a-number")).schema_errors
        assert _audit(_row(attempts="-1")).schema_errors

    def test_legacy_row_without_attempts_is_treated_as_blank(self) -> None:
        row = _row()
        row.pop("attempts", None)
        assert not _audit(row).schema_errors

    def test_shape_migration_and_conflict_are_distinguished(self) -> None:
        move = _audit(_row(shape="P-20-example", park_class=""))
        assert len(move.shape_migrations) == 1
        conflict = _audit(_row(shape="P-20-example", park_class="reg-alloc"))
        assert len(conflict.shape_conflicts) == 1

    def test_ship_coverage_requires_a_shipped_event_for_each_flip(self) -> None:
        flips = {"cm-main-tier-sweep-99": [{"module": "main", "addr": "0x02000010"}]}
        rows = [_row(result="parked", brief="cm-main-tier-sweep-99")]
        errors = validate_attempts.audit_ship_coverage(flips, rows)
        assert errors and errors[0]["missing"] == flips["cm-main-tier-sweep-99"]

    def test_ship_coverage_history_shape_rejects_empty_snapshot(self) -> None:
        try:
            _assert_ship_flip_shape([])
        except AssertionError:
            return
        raise AssertionError("an empty history snapshot must fail loudly")


class TestValidateAttemptsLiveLedger(unittest.TestCase):
    def test_committed_ledger_has_no_hard_validation_errors(self) -> None:
        report = validate_attempts.audit_file(
            Path(__file__).resolve().parents[1]
            / "docs/ledger/attempts.tsv"
        )
        assert not report.error_count

    def test_committed_ledger_c_lever_exemption_is_property_shaped(self) -> None:
        report = validate_attempts.audit_file(
            Path(__file__).resolve().parents[1]
            / "docs/ledger/attempts.tsv"
        )
        _assert_c_lever_exemption_shape(report)
        assert not report.error_count

    def test_ship_coverage_history_is_not_vacuous(self) -> None:
        rounds = validate_attempts._history_ship_flips(validate_attempts.ROOT)
        _assert_ship_flip_shape(rounds["cm-main-tier-sweep-7"])


if __name__ == "__main__":
    unittest.main()
