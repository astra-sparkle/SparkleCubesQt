"""SparkleCubes Qt/KDE frontend."""

import sys
from pathlib import Path

from ._version import __version__

__all__ = ["__version__"]


def _ensure_core_importable() -> None:
    try:
        import sparkle_cubes  # noqa: F401
    except ModuleNotFoundError:
        sibling = Path(__file__).resolve().parents[3] / "SparkleCubes" / "src"
        if sibling.is_dir():
            sys.path.insert(0, str(sibling))


_ensure_core_importable()
