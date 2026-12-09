#!/usr/bin/env python3
"""Build app/build/fmm-o.fwsc on native Windows (Docker-backed fm1-base build).

fm1-base's tools/build.py assumes a POSIX host for a few spots (os.getuid,
Path("/work"), backslash argument paths, toolchain symlinks). This wrapper
works around all of them without modifying fm1-base:

1. re-extracts the pinned JieLi toolchain tarball with symlinks dereferenced
   (Windows tar extraction leaves broken junctions) into %TEMP%/opencode/,
   unless JIELI_TOOLCHAIN already points at a usable tree;
2. writes a patched copy of build.py (tools/_build_win.py inside fm1-base,
   deleted afterwards) fixing the POSIX-only lines;
3. runs it with os.getuid/getgid shimmed and a Docker Hub image override
   (JIELI_DOCKER_IMAGE, default debian:bookworm-slim) when the pinned
   gcr.io image cannot be pulled.

Usage:  python tools\\build_fwsc_windows.py [FM1_BASE_DIR] [APP_DIR]
Defaults: ..\\fm1-base and .\\app relative to this repo.
"""
import os
import pathlib
import runpy
import shutil
import sys
import tarfile

REPO = pathlib.Path(__file__).resolve().parent.parent
BASE = pathlib.Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else (REPO.parent / "fm1-base").resolve()
APP = pathlib.Path(sys.argv[2]).resolve() if len(sys.argv) > 2 else (REPO / "app").resolve()
PATCHED = BASE / "tools" / "_build_win.py"


def clang_ok(d: pathlib.Path) -> bool:
    try:
        return (d / "pi32v2" / "bin" / "clang").exists()
    except OSError:
        return False


def deref_extract(tarball: pathlib.Path, dst: pathlib.Path) -> pathlib.Path:
    """Extract a toolchain tarball (top dir stripped), symlinks as real files."""
    if clang_ok(dst):
        return dst
    print(f"extracting toolchain (dereferenced) -> {dst}")
    dst.mkdir(parents=True, exist_ok=True)
    links = []

    def strip_top(name):
        parts = name.split("/", 1)
        return parts[1] if len(parts) == 2 else ""

    with tarfile.open(tarball, "r:xz") as t:
        for m in t.getmembers():
            rel = strip_top(m.name)
            if not rel:
                continue
            out = dst.joinpath(*rel.split("/"))
            if m.isdir():
                out.mkdir(parents=True, exist_ok=True)
            elif m.issym() or m.islnk():
                links.append((rel, m.linkname))
                out.parent.mkdir(parents=True, exist_ok=True)
            elif m.isfile():
                out.parent.mkdir(parents=True, exist_ok=True)
                with open(out, "wb") as fh:
                    shutil.copyfileobj(t.extractfile(m), fh)

    def resolve(rel, linkname, depth=0):
        import posixpath
        target = posixpath.normpath(posixpath.join(posixpath.dirname(rel), linkname))
        tpath = dst.joinpath(*target.split("/"))
        if tpath.is_file():
            return tpath
        for r2, l2 in links:
            if r2 == target:
                return resolve(r2, l2, depth + 1)
        return tpath

    for rel, linkname in links:
        src = resolve(rel, linkname)
        out = dst.joinpath(*rel.split("/"))
        out.parent.mkdir(parents=True, exist_ok=True)
        if src.is_dir():
            if out.exists():
                shutil.rmtree(out)
            shutil.copytree(src, out)
        else:
            shutil.copyfile(src, out)
    return dst


def find_toolchain() -> pathlib.Path:
    env = os.environ.get("JIELI_TOOLCHAIN")
    if env and clang_ok(pathlib.Path(env)):
        return pathlib.Path(env)
    tc_root = BASE / ".toolchain"
    for cand in sorted(tc_root.glob("jieli/*/pi32v2")):
        d = cand.parent
        if clang_ok(d):
            return d
    tars = sorted((tc_root / "downloads").glob("jieli-linux-toolchains-*.tar.xz"))
    if not tars:
        raise SystemExit("no JieLi toolchain tarball under fm1-base/.toolchain/downloads; run its setup first")
    dst = pathlib.Path(os.environ.get("TEMP", ".")) / "opencode" / "jieli-toolchain"
    return deref_extract(tars[0], dst)


def write_patched():
    src = (BASE / "tools" / "build.py").read_text(encoding="utf-8")
    reps = [
        ('Path("/work")', '__import__("pathlib").PurePosixPath("/work")'),
        ("rel = [os.path.relpath(Path(a).resolve(), cwd) if isinstance(a, Path) else a for a in args]",
         "rel = [os.path.relpath(Path(a).resolve(), cwd).replace(chr(92), \"/\") if isinstance(a, Path) else a for a in args]\n"
         "    rel = [a.replace(chr(92), \"/\") if isinstance(a, str) else a for a in rel]"),
    ]
    for old, new in reps:
        assert old in src, f"pattern not found (build.py changed?): {old[:60]}"
        src = src.replace(old, new)
    PATCHED.write_text(src, encoding="utf-8")


def main():
    os.getuid = lambda: 1000  # noqa: E731 - Docker --user value only
    os.getgid = lambda: 1000  # noqa: E731
    os.environ["JIELI_TOOLCHAIN"] = str(find_toolchain())
    os.environ.setdefault("X0X_FONTSET", "terminus")
    os.environ.setdefault("JIELI_DOCKER_IMAGE", "debian:bookworm-slim")
    write_patched()
    sys.argv = ["build.py", str(APP)]
    try:
        runpy.run_path(str(PATCHED), run_name="__main__")
    finally:
        PATCHED.unlink(missing_ok=True)
    fwsc = APP / "build" / "fmm-o.fwsc"
    print(f"built: {fwsc} ({fwsc.stat().st_size} B) -- test it in fm1-emu (docs/TESTING.md)")


if __name__ == "__main__":
    main()
