"""Make a deterministic, source-only Unreal plugin ZIP from a Git commit."""
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo
import argparse
import hashlib
import json
import subprocess

ROOT = Path(__file__).resolve().parents[1]


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, timeout=30)


def package(ref, directory):
    revision = git("rev-parse", "--verify", f"{ref}^{{commit}}").decode().strip()
    names = git("ls-tree", "-r", "--name-only", revision, "--",
                "LICENSE", "RallyDynamics.uplugin", "Source/RallyDynamics").decode().splitlines()
    files = {}
    for path in names:
        if path not in ("LICENSE", "RallyDynamics.uplugin") and not path.endswith(
                (".Build.cs", ".h", ".cpp", ".inl")):
            raise ValueError(f"Unexpected file in plugin source: {path}")
        files[path] = git("show", f"{revision}:{path}")
    version = json.loads(files["RallyDynamics.uplugin"])["VersionName"]
    if not all(n.isdecimal() for n in version.split(".")):
        raise ValueError("Invalid version")
    out = directory / f"RallyDynamics-v{version}.zip"
    directory.mkdir(parents=True, exist_ok=True)
    with ZipFile(out, "x") as z:
        for name, body in sorted(files.items()):
            info = ZipInfo("RallyDynamics/" + name)
            info.create_system = 3
            info.external_attr = 0o100644 << 16
            z.writestr(info, body, compress_type=ZIP_DEFLATED)
    with ZipFile(out) as z:
        assert z.testzip() is None and len(z.namelist()) == len(files)
        for name, body in files.items():
            assert z.read("RallyDynamics/" + name) == body
    print(revision, out, len(files), "files", hashlib.sha256(out.read_bytes()).hexdigest())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ref", default="HEAD")
    parser.add_argument("--out", type=Path, default=ROOT / "tmp" / "packages")
    args = parser.parse_args()
    package(args.ref, args.out)
