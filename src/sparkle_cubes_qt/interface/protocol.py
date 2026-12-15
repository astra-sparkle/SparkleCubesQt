"""Protocol with SparkleCubes Core: result unpacking and update-all semantics.

The frontend never decides how packages are updated. It submits "update all"
with an exclusion list, and this module hands that request to Core/Providers.
"""

from __future__ import annotations

from dataclasses import dataclass, field
from collections.abc import Iterable, Sequence

from sparkle_cubes.core.models import BackendResult, UpdateItem


@dataclass
class Outcome:
    """Toolkit-neutral outcome of a Core call."""

    data: object
    error: str | None = None

    @property
    def ok(self) -> bool:
        return self.error is None


@dataclass
class UpdateOutcome(Outcome):
    handled: list[str] = field(default_factory=list)
    errors: list[str] = field(default_factory=list)


def unpack(result: BackendResult) -> Outcome:
    return Outcome(data=result.data, error=result.error)


def _provider_keys(provider: object) -> set[str]:
    keys: set[str] = set()
    source = getattr(provider, "source", None)
    if isinstance(source, str) and source:
        keys.add(source.casefold())
    class_name = type(provider).__name__.casefold()
    if class_name.endswith("provider"):
        class_name = class_name[: -len("provider")]
    if class_name:
        keys.add(class_name)
    return keys


async def apply_all_updates(
    service, exclude: Sequence[str] = ()
) -> UpdateOutcome:
    """Ask Core to update everything except ``exclude``.

    Preferred path: ``service.apply_updates(exclude=...)`` once upstream Core
    exposes it. Until then this falls back to each Provider's ``apply_updates``
    iterator, filtered by the exclusion list.
    """

    excluded = set(exclude)
    direct = getattr(service, "apply_updates", None)
    if callable(direct):
        result = await direct(exclude=tuple(excluded))
        return UpdateOutcome(
            data=result.data,
            error=result.error,
            handled=list(result.data or ()),
            errors=[] if result.error is None else [result.error],
        )

    updates_result = await service.refresh_updates()
    updates = list(updates_result.data)
    errors: list[str] = []
    if updates_result.error:
        errors.append(updates_result.error)

    pending = [item for item in updates if item.package_id not in excluded]
    if not pending:
        return UpdateOutcome(
            data=[],
            error=errors[0] if errors else None,
            handled=[],
            errors=errors,
        )

    providers = list(service.backend.registry.providers)
    handled: list[str] = []
    remaining: list[UpdateItem] = list(pending)

    for provider in providers:
        if not remaining:
            break
        keys = _provider_keys(provider)
        matched = [item for item in remaining if item.source.casefold() in keys]
        if not matched:
            continue
        remaining = [item for item in remaining if item not in matched]
        try:
            iterator = provider.apply_updates(matched)
            if hasattr(iterator, "__aiter__"):
                async for _line in iterator:
                    pass
            elif iterator is not None:
                result = iterator
                if hasattr(result, "__await__"):
                    await result
            handled.extend(item.package_id for item in matched)
        except Exception as exc:  # noqa: BLE001 - reported to the UI
            errors.append(f"{type(provider).__name__}: {exc}")

    for item in remaining:
        errors.append(f"没有可用于更新 {item.package_id}（{item.source}）的来源。")

    error = errors[0] if errors else None
    return UpdateOutcome(data=handled, error=error, handled=handled, errors=errors)


def format_size(size: int | None) -> str:
    if size is None:
        return ""
    value = float(size)
    for unit in ("B", "KB", "MB", "GB", "TB"):
        if value < 1024 or unit == "TB":
            return f"{int(value)} B" if unit == "B" else f"{value:.1f} {unit}"
        value /= 1024
    return ""
