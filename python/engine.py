from pathlib import Path
import sys

build_dir = (
    Path(__file__).resolve().parent.parent
    / "out"
    / "build"
    / "windows-msvc"
    / "Debug"
)

if str(build_dir) not in sys.path:
    sys.path.insert(0, str(build_dir))

import quantforge

pricer = quantforge.BlackScholesPricer()