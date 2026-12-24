"""Download the project's external tools and verify extracted executables.

Parts are adapted from zeldaret/ph (CC0, https://github.com/zeldaret/ph); see THIRD-PARTY.md.
"""
from __future__ import annotations

import argparse
from collections.abc import Callable
import hashlib
import io
import json
import sys
import re
import shutil
import stat
import subprocess
import tarfile
import tempfile
import zipfile
from pathlib import Path
import requests

from get_platform import Platform, get_platform

HASHES = json.loads(Path(__file__).with_name("tool_hashes.json").read_text(encoding="utf-8"))


def dsd_url(tag: str, host: Platform) -> str:
    return f"https://github.com/AetiasHax/ds-decomp/releases/download/{tag}/dsd-{host.system}-{host.machine}{host.exe}"


def mwccarm_url(tag: str, host: Platform) -> str:
    del tag, host
    return "http://decomp.aetias.com/files/mwccarm.zip"


def wibo_url(tag: str, host: Platform) -> str:
    del host
    return f"https://github.com/decompals/wibo/releases/download/{tag}/wibo"


def objdiff_url(tag: str, host: Platform) -> str:
    return f"https://github.com/encounter/objdiff/releases/download/{tag}/objdiff-cli-{host.system}-{host.machine}{host.exe}"


def arm_binutils_url(tag: str, host: Platform) -> str:
    sysmap = {"windows": "win32", "linux": "linux", "macos": "darwin"}
    archmap = {"x86_64": "x64", "arm64": "arm64", "aarch64": "arm64"}
    ver = tag.lstrip("v")
    triple = f"{sysmap[host.system]}-{archmap[host.machine]}"
    ext = "zip" if host.system == "windows" else "tar.gz"
    return f"https://github.com/xpack-dev-tools/arm-none-eabi-gcc-xpack/releases/download/{tag}/xpack-arm-none-eabi-gcc-{ver}-{triple}.{ext}"


def _cache_marker(tool: str, tag: str, url: str, path: Path) -> Path:
    identity = f"{tool}\n{tag}\n{url}\n".encode()
    digest = hashlib.sha256(identity).hexdigest()[:16]
    destination = path / "mwccarm" if tool == "mwccarm" else path
    return destination / f".download-tool-{tool}-{digest}.complete"


def _checked_files(expected: dict[str, str], read: Callable[[str], bytes]) -> dict[str, bytes]:
    """Keep the checked bytes so installation never reopens the source."""
    files = {}
    for name, digest in expected.items():
        try:
            data = read(name)
        except (KeyError, FileNotFoundError) as exc:
            raise RuntimeError(f"Missing required file: {name}") from exc
        actual = hashlib.sha256(data).hexdigest()
        if actual != digest:
            raise RuntimeError(f"SHA-256 mismatch for {name}: expected {digest}, got {actual}")
        files[name] = data
    return files


def _checked_bundle(tool: str, expected: dict[str, str], source: Path | bytes) -> dict[str, bytes]:
    if isinstance(source, Path):
        if tool == "mwccarm" and not (source / "mwccarm").is_dir():
            return _checked_files(expected, lambda name: (source / name.removeprefix("mwccarm/")).read_bytes())
        return _checked_files(expected, lambda name: (source / name).read_bytes())

    with zipfile.ZipFile(io.BytesIO(source)) as archive:
        # Accept a flat or wrapped bundle, but never mix different directories.
        base = "mwccarm/" if tool == "mwccarm" else ""
        names = {name: name.removeprefix(base) for name in expected}
        first = next(iter(names.values()))
        members = set(archive.namelist())
        prefixes = [base, ""]
        prefixes.extend(member[:-len(first)] for member in archive.namelist()
                        if member.endswith("/" + first))
        for prefix in dict.fromkeys(prefixes):
            if all(prefix + name in members for name in names.values()):
                break
        else:
            raise RuntimeError(f"Missing required files for {tool} under a single ZIP prefix")
        return _checked_files(expected, lambda name: archive.read(prefix + names[name]))


def _downloaded_binaries(tool: str, path: Path, host: Platform) -> list[Path]:
    if tool != "arm-binutils":
        return []
    return [
        path / "bin" / f"arm-none-eabi-objdump{host.exe}",
        path / "bin" / f"arm-none-eabi-as{host.exe}",
    ]


def verify_downloaded_tool(
    tool: str,
    path: Path,
    host: Platform,
    *,
    runner: Callable[..., subprocess.CompletedProcess] = subprocess.run,
) -> None:
    """Fail clearly if an extracted tool exists but cannot actually launch."""
    for binary in _downloaded_binaries(tool, path, host):
        if not binary.is_file():
            raise RuntimeError(f"Downloaded {tool} is missing required binary: {binary}")
        try:
            result = runner(
                [str(binary), "--version"], capture_output=True, text=True, timeout=10
            )
        except OSError as exc:
            raise RuntimeError(f"Downloaded {tool} failed to launch: {binary}: {exc}") from exc
        output = "\n".join(
            filter(None, [(result.stdout or "").strip(), (result.stderr or "").strip()])
        )
        if result.returncode != 0:
            detail = output or f"exit code {result.returncode}"
            raise RuntimeError(f"Downloaded {tool} failed its runtime check: {binary}\n{detail}")
        if not output:
            raise RuntimeError(f"Downloaded {tool} ran but produced no version output: {binary}")


def _extract_arm_binutils(content: bytes, url: str, path: Path, host: Platform) -> None:
    """Extract objdump, as, and their bundled runtime libraries."""
    exe = re.escape(host.exe)
    if url.endswith(".zip"):
        archive = zipfile.ZipFile(io.BytesIO(content))
        names = archive.namelist()
        read = archive.read
    else:
        archive = tarfile.open(fileobj=io.BytesIO(content), mode="r:gz")
        names = [member.name for member in archive.getmembers() if member.isfile()]

        def read(name: str) -> bytes:
            extracted = archive.extractfile(name)
            if extracted is None:
                raise RuntimeError(f"Archive member disappeared: {name}")
            return extracted.read()

    bin_re = re.compile(
        rf"(?:^|/)bin/(arm-none-eabi-objdump{exe}|arm-none-eabi-as{exe}"
        + (r"|[^/]+\.dll" if host.system == "windows" else "")
        + r")$"
    )
    lib_re = None if host.system == "windows" else re.compile(r"(/lib/.*|/arm-none-eabi/lib/.*)")
    bindir = path / "bin"
    bindir.mkdir(parents=True, exist_ok=True)
    count = 0
    for member in names:
        if bin_re.search(member):
            out = bindir / member.rsplit("/", 1)[-1]
            out.write_bytes(read(member))
            out.chmod(out.stat().st_mode | stat.S_IEXEC)
            count += 1
        elif lib_re is not None and lib_re.search(member) and not member.endswith("/"):
            out = path / member.split("/", 1)[1]
            if not out.resolve().is_relative_to(path.resolve()):
                raise RuntimeError(f"Invalid archive path: {member}")
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_bytes(read(member))
            count += 1
    print(f"Extracted {count} arm-binutils file(s) to {path}")


def main(argv: list[str] | None = None) -> int:
    host = get_platform()
    if host is None:
        return 1
    parser = argparse.ArgumentParser()
    parser.add_argument("tool", choices=["dsd", "mwccarm", "wibo", "objdiff", "arm-binutils"])
    parser.add_argument("tag")
    parser.add_argument("--path", type=Path, required=True)
    parser.add_argument("--local", type=Path, help="Use a local archive, folder or executable offline")
    args = parser.parse_args(argv)
    try:
        return _install(args, host)
    except (RuntimeError, OSError, subprocess.TimeoutExpired, zipfile.BadZipFile, tarfile.TarError) as exc:
        print(f"{args.tool}: {exc}", file=sys.stderr)
        return 1


def _install(args: argparse.Namespace, host: Platform) -> int:
    url_builders = {
        "dsd": dsd_url,
        "mwccarm": mwccarm_url,
        "wibo": wibo_url,
        "objdiff": objdiff_url,
        "arm-binutils": arm_binutils_url,
    }
    download_url = url_builders[args.tool](args.tag, host)
    cache_marker = _cache_marker(args.tool, args.tag, download_url, args.path)
    key = "mwccarm" if args.tool == "mwccarm" else f"{args.tool}-{host.system}-{host.machine}"
    expected = HASHES.get(key)
    if not expected:
        if key in {"mwccarm", "dsd-windows-x86_64", "arm-binutils-windows-x86_64"}:
            raise RuntimeError(f"Missing SHA-256 list for {key}")
        print(f"Warning: no SHA-256 list for {key}", file=sys.stderr)

    if args.tool == "mwccarm" and args.local is None and cache_marker.is_file():
        _checked_files(expected, lambda name: (args.path / name).read_bytes())
        print(f"Verified cached {args.tool} {args.tag}")
        return 0

    if args.local is None:
        print(f"Downloading {args.tool} {args.tag}...")
        try:
            response = requests.get(download_url, timeout=60)
            response.raise_for_status()
            source = response.content
        except requests.RequestException as exc:
            raise RuntimeError(f"download failed: {exc}") from exc
    else:
        source = args.local if args.local.is_dir() else args.local.read_bytes()

    target = cache_marker.parent if args.tool == "mwccarm" else args.path
    target.parent.mkdir(parents=True, exist_ok=True)
    work = Path(tempfile.mkdtemp(dir=target.parent, prefix=".download-"))
    staged = work / "new"
    backup = work / "previous"
    keep_backup = False
    try:
        _stage(args.tool, source, expected, download_url, staged, host)
        verify_downloaded_tool(args.tool, staged, host)
        if args.tool == "mwccarm":
            origin = "local" if args.local is not None else download_url
            (staged / cache_marker.name).write_text(
                f"{args.tool}\n{args.tag}\n{origin}\n", encoding="utf-8"
            )

        # Windows cannot replace a populated directory in one rename.
        if staged.is_dir() and target.is_dir():
            target.replace(backup)
            keep_backup = True
            try:
                staged.replace(target)
            except BaseException:
                try:
                    backup.replace(target)
                except OSError as exc:
                    raise RuntimeError(f"Restore failed. Previous tool saved at {backup}") from exc
                keep_backup = False
                raise
            keep_backup = False
        else:
            staged.replace(target)
    finally:
        if not keep_backup:
            try:
                shutil.rmtree(work)
            except OSError as exc:
                print(f"Warning: could not clean up {work}: {exc}", file=sys.stderr)
    return 0


def _stage(tool: str, source: Path | bytes, expected: dict[str, str] | None,
           url: str, staged: Path, host: Platform) -> None:
    if tool in {"mwccarm", "arm-binutils"}:
        if expected:
            files = _checked_bundle(tool, expected, source)
            for name, data in files.items():
                out = staged / (name.removeprefix("mwccarm/") if tool == "mwccarm" else name)
                out.parent.mkdir(parents=True, exist_ok=True)
                out.write_bytes(data)
                out.chmod(out.stat().st_mode | stat.S_IEXEC)
        elif isinstance(source, Path):
            raise RuntimeError("Use a local binutils archive on this platform")
        else:
            _extract_arm_binutils(source, url, staged, host)
    else:
        if isinstance(source, Path):
            filename = {"objdiff": "objdiff-cli", "dsd": "dsd", "wibo": "wibo"}[tool]
            source = (source / (filename + host.exe)).read_bytes()
        if expected:
            _checked_files(expected, lambda name: source)
        staged.write_bytes(source)
        staged.chmod(staged.stat().st_mode | stat.S_IEXEC)


if __name__ == "__main__":
    raise SystemExit(main())
