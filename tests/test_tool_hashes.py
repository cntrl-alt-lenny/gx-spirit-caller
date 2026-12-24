import hashlib
import io
import subprocess
import sys
import tempfile
import unittest
from contextlib import redirect_stderr
import zipfile
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import download_tool as dt  # noqa: E402

CC = "mwccarm/2.0/sp1p5/mwccarm.exe"
DLL = "mwccarm/2.0/sp1p5/lmgr8c.dll"
AS = "bin/arm-none-eabi-as.exe"
OBJDUMP = "bin/arm-none-eabi-objdump.exe"


def bundle(files):
    stream = io.BytesIO()
    with zipfile.ZipFile(stream, "w") as archive:
        for name, data in files.items():
            archive.writestr(name, data)
    return stream.getvalue()


class TestToolHashes(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
        host = SimpleNamespace(system="windows", machine="x86_64", exe=".exe")
        self.enterContext(patch.object(dt, "get_platform", return_value=host))
        self.get = self.enterContext(patch.object(dt.requests, "get", side_effect=AssertionError("network")))
        digest = hashlib.sha256(b"good").hexdigest()
        self.enterContext(patch.object(dt, "HASHES", {
            "mwccarm": {CC: digest, DLL: digest},
            "dsd-windows-x86_64": {"dsd.exe": digest},
            "arm-binutils-windows-x86_64": {AS: digest, OBJDUMP: digest},
        }))

    def install(self, source=None, tool="mwccarm", error=None):
        args = [tool, "latest", "--path", str(self.root / "out")]
        if source:
            args.extend(["--local", str(source)])
        with redirect_stderr(io.StringIO()) as stderr:
            result = dt.main(args)
        if error:
            self.assertNotEqual(result, 0)
            self.assertIn(error, stderr.getvalue())
        else:
            self.assertEqual(result, 0, stderr.getvalue())

    def test_download_checks_dll_before_install(self):
        self.get.side_effect = None
        self.get.return_value.content = bundle({CC: b"good", DLL: b"bad"})
        self.install(error=DLL)
        self.assertFalse((self.root / "out" / CC).exists())

    def test_local_zip_cache_and_folder(self):
        source = self.root / "test.zip"
        source.write_bytes(bundle({CC: b"good", DLL: b"good", "extra.dll": b"other"}))
        self.install(source)
        self.install()
        dest = self.root / "out"
        self.assertFalse((dest / "extra.dll").exists())
        (dest / CC).write_bytes(b"changed")
        self.install(error=CC)
        (dest / CC).unlink()
        self.install(error=CC)
        folder = self.root / "copy"
        (folder / CC).parent.mkdir(parents=True)
        (folder / CC).write_bytes(b"good")
        self.install(folder, error=DLL)
        (folder / DLL).write_bytes(b"good")
        self.install(folder / "mwccarm")
        self.assertEqual((dest / CC).read_bytes(), b"good")
        (folder / DLL).write_bytes(b"bad")
        self.install(folder, error=DLL)
        self.assertEqual((dest / DLL).read_bytes(), b"good")

    def test_single_binary(self):
        source = self.root / "dsd.exe"
        source.write_bytes(b"bad")
        self.install(source, "dsd", error="dsd.exe")
        self.assertFalse((self.root / "out").exists())
        source.write_bytes(b"good")
        self.install(source, "dsd")
        self.assertEqual((self.root / "out").read_bytes(), b"good")

    def test_binutils_checked_before_launch(self):
        source = self.root / "test.zip"
        source.write_bytes(bundle({"x/" + AS: b"bad", "x/" + OBJDUMP: b"good"}))
        with patch.object(dt, "verify_downloaded_tool") as launch:
            self.install(source, "arm-binutils", error="arm-none-eabi-as.exe")
            launch.assert_not_called()
        self.assertFalse((self.root / "out").exists())

    def test_complete_binutils_prefix(self):
        source = self.root / "test.zip"
        source.write_bytes(bundle({"partial/" + AS: b"bad", "x/" + AS: b"good",
                                   "x/" + OBJDUMP: b"good"}))
        with patch.object(dt, "verify_downloaded_tool"):
            self.install(source, "arm-binutils")
        self.assertEqual((self.root / "out" / OBJDUMP).read_bytes(), b"good")

    def test_flat_compiler_zip_with_stray_directory(self):
        source = self.root / "test.zip"
        source.write_bytes(bundle({"mwccarm/": b"", CC.split("/", 1)[1]: b"good",
                                   DLL.split("/", 1)[1]: b"good"}))
        self.install(source)
        self.install()

    def test_second_write_failure_preserves_compiler(self):
        source = self.root / "test.zip"
        source.write_bytes(bundle({CC: b"good", DLL: b"good"}))
        dest = self.root / "out"
        (dest / CC).parent.mkdir(parents=True)
        (dest / CC).write_bytes(b"old")
        write = Path.write_bytes

        def fail_dll(path, data):
            if path.name == "lmgr8c.dll":
                raise OSError("disk full")
            return write(path, data)

        with patch.object(Path, "write_bytes", fail_dll):
            self.install(source, error="disk full")
        self.assertEqual((dest / CC).read_bytes(), b"old")
        self.assertEqual(list(dest.iterdir()), [dest / "mwccarm"])

    def test_failed_version_preserves_binutils(self):
        source = self.root / "test.zip"
        source.write_bytes(bundle({AS: b"good", OBJDUMP: b"good"}))
        dest = self.root / "out"
        (dest / AS).parent.mkdir(parents=True)
        (dest / AS).write_bytes(b"old")
        with patch.object(dt, "verify_downloaded_tool", side_effect=RuntimeError("broken")):
            self.install(source, "arm-binutils", error="broken")
        self.assertEqual((dest / AS).read_bytes(), b"old")
        self.assertFalse((dest / OBJDUMP).exists())
        self.assertEqual(set(self.root.iterdir()), {source, dest})

    def test_timeout_leaves_no_unpinned_bundle(self):
        dt.get_platform.return_value.machine = "arm64"
        source = self.root / "test.zip"
        source.write_bytes(bundle({AS: b"good", OBJDUMP: b"good"}))
        timeout = subprocess.TimeoutExpired("as --version", 10)
        with patch.object(dt, "verify_downloaded_tool", side_effect=timeout):
            self.install(source, "arm-binutils", error="timed out")
        self.assertEqual(list(self.root.iterdir()), [source])

    def test_failed_single_binary_replace_preserves_old_file(self):
        source = self.root / "dsd.exe"
        source.write_bytes(b"good")
        dest = self.root / "out"
        dest.write_bytes(b"old")
        with patch.object(Path, "replace", side_effect=PermissionError("locked")):
            self.install(source, "dsd", error="locked")
        self.assertEqual(dest.read_bytes(), b"old")
        self.assertEqual(set(self.root.iterdir()), {source, dest})

    def test_failed_directory_replace_restores_previous_bundle(self):
        source = self.root / "test.zip"
        source.write_bytes(bundle({CC: b"good", DLL: b"good"}))
        dest = self.root / "out"
        (dest / CC).parent.mkdir(parents=True)
        (dest / CC).write_bytes(b"old")
        replace = Path.replace

        def fail_install(path, target):
            if target == dest / "mwccarm" and (path / "2.0/sp1p5/lmgr8c.dll").exists():
                raise PermissionError("locked")
            return replace(path, target)

        with patch.object(Path, "replace", fail_install):
            self.install(source, error="locked")
        self.assertEqual((dest / CC).read_bytes(), b"old")
        self.assertEqual(list(dest.iterdir()), [dest / "mwccarm"])

    def test_download_error_reports_source(self):
        self.get.side_effect = dt.requests.RequestException("offline")
        self.install(error="download failed: offline")
        self.assertFalse((self.root / "out").exists())
