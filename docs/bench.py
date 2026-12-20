"""Download the verified Language Index runner into an isolated local directory."""

import hashlib
import io
import os
from pathlib import Path
import platform
import subprocess
import sys
import tempfile
import zipfile

KIT = "df33ab10765dd52547177b5606b82cbfced27791be97efac1e4a057df25c2a32"
NATIVE = "da313cc5585acdc2429013ac1dff76ef27edba1637ee7a096b0930d4d38ea8d1"


def install(root, name, digest):
    url = "https://metal-lang.org/" + name + "?v=" + digest[:12]
    print("Installing", name, flush=True)
    data = subprocess.check_output(
        [
            "curl",
            "-q",
            "-fsSL",
            "--proto",
            "=https",
            "--max-time",
            "90",
            "--retry",
            "2",
            "--max-filesize",
            "16777216",
            url,
        ],
        stdin=subprocess.DEVNULL,
    )
    if hashlib.sha256(data).hexdigest() != digest:
        raise SystemExit(
            f"Checksum failed for {name}. Fetch the current command and retry."
        )
    with zipfile.ZipFile(io.BytesIO(data)) as archive:
        archive.extractall(root)


def main():
    if sys.version_info < (3, 10) or sys.platform not in ("linux", "darwin"):
        raise SystemExit("Use Python 3.10+ on Linux, WSL2 or macOS.")
    home = (
        Path(os.environ.get("XDG_CACHE_HOME") or Path.home() / ".cache")
        / "language-index"
    )
    home.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=home) as folder:
        root = Path(folder)
        install(root, "bench-kit.zip", KIT)
        if sys.platform == "linux" and platform.machine() == "x86_64":
            install(root, "bench-linux.zip", NATIVE)
        args = [
            sys.executable,
            "-E",
            "-s",
            "-B",
            "-m",
            "evaluation.matched.local",
            "--results",
            str(Path.cwd()),
            *sys.argv[1:],
        ]
        raise SystemExit(subprocess.call(args, cwd=root))


if __name__ == "__main__":
    try:
        main()
    except (OSError, subprocess.CalledProcessError, zipfile.BadZipFile) as error:
        raise SystemExit(f"Install failed. {error}") from None
