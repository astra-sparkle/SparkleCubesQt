import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "src"))
sys.path.insert(0, str(ROOT.parent / "SparkleCubes" / "src"))

from sparkle_cubes_qt.style.palette import (
    contrast_ratio,
    derive_accent,
    ensure_contrast,
    hex_to_rgb,
    rgb_to_hex,
)


def test_hex_roundtrip():
    assert hex_to_rgb("#2f7cf6") == (47, 124, 246)
    assert rgb_to_hex((47, 124, 246)) == "#2f7cf6"


def test_accent_reaches_contrast_on_light_background():
    background = (255, 255, 255)
    accent = derive_accent((47, 124, 246), background)
    assert contrast_ratio(accent, background) >= 4.5


def test_light_highlight_darkened_for_light_background():
    background = (255, 255, 255)
    accent = ensure_contrast((240, 240, 120), background, 4.5)
    assert contrast_ratio(accent, background) >= 4.5


def test_already_contrasting_color_is_preserved():
    color = (20, 40, 120)
    assert ensure_contrast(color, (255, 255, 255), 4.5) == color
