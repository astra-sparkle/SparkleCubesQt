"""Accent color derivation and contrast correction (toolkit-free helpers)."""

from __future__ import annotations

import colorsys

RGB = tuple[int, int, int]


def _clamp(value: float) -> float:
    return max(0.0, min(1.0, value))


def _channel_to_linear(channel: float) -> float:
    if channel <= 0.04045:
        return channel / 12.92
    return ((channel + 0.055) / 1.055) ** 2.4


def relative_luminance(color: RGB) -> float:
    r, g, b = (channel / 255.0 for channel in color)
    return (
        0.2126 * _channel_to_linear(r)
        + 0.7152 * _channel_to_linear(g)
        + 0.0722 * _channel_to_linear(b)
    )


def contrast_ratio(first: RGB, second: RGB) -> float:
    lighter, darker = sorted(
        (relative_luminance(first), relative_luminance(second)), reverse=True
    )
    return (lighter + 0.05) / (darker + 0.05)


def _luminance_from_hls(lightness: float, saturation: float, hue: float) -> RGB:
    r, g, b = colorsys.hls_to_rgb(hue, lightness, saturation)
    return (round(r * 255), round(g * 255), round(b * 255))


def _with_lightness(color: RGB, lightness: float) -> RGB:
    r, g, b = (channel / 255.0 for channel in color)
    hue, _, saturation = colorsys.rgb_to_hls(r, g, b)
    return _luminance_from_hls(lightness, saturation, hue)


def ensure_contrast(color: RGB, background: RGB, minimum: float = 4.5) -> RGB:
    """Nudge ``color`` lightness until it reaches ``minimum`` contrast on ``background``."""

    if contrast_ratio(color, background) >= minimum:
        return color
    background_luminance = relative_luminance(background)
    darken = background_luminance > 0.5
    r, g, b = (channel / 255.0 for channel in color)
    hue, lightness, saturation = colorsys.rgb_to_hls(r, g, b)

    best = color
    best_ratio = contrast_ratio(color, background)
    step = 0.02
    for _ in range(50):
        lightness = _clamp(lightness - step if darken else lightness + step)
        candidate = _luminance_from_hls(lightness, saturation, hue)
        ratio = contrast_ratio(candidate, background)
        if ratio > best_ratio:
            best, best_ratio = candidate, ratio
        if ratio >= minimum:
            return candidate
    return best


def derive_accent(highlight: RGB, background: RGB) -> RGB:
    """Derive an accent color from the system highlight, corrected for contrast."""

    return ensure_contrast(highlight, background, minimum=4.5)


def rgb_to_hex(color: RGB) -> str:
    return "#{:02x}{:02x}{:02x}".format(*color)


def hex_to_rgb(value: str) -> RGB:
    text = value.strip().lstrip("#")
    if len(text) == 3:
        text = "".join(character * 2 for character in text)
    if len(text) != 6:
        raise ValueError(f"Unsupported color value: {value}")
    return (int(text[0:2], 16), int(text[2:4], 16), int(text[4:6], 16))
