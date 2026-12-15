import asyncio
import sys
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "src"))
sys.path.insert(0, str(ROOT.parent / "SparkleCubes" / "src"))

from sparkle_cubes.core.models import BackendResult, UpdateItem
from sparkle_cubes_qt.interface.protocol import apply_all_updates, unpack


@dataclass
class FakeResult:
    data: object
    error: str | None = None


class FakeProvider:
    def __init__(self, source):
        self.source = source
        self.received = None

    async def apply_updates(self, items):
        self.received = [item.package_id for item in items]
        yield "done"


class FakeRegistry:
    def __init__(self, providers):
        self.providers = providers


class FakeBackend:
    def __init__(self, providers):
        self.registry = FakeRegistry(providers)


class FakeService:
    def __init__(self, providers, updates, error=None):
        self.backend = FakeBackend(providers)
        self._updates = updates
        self._error = error

    async def refresh_updates(self):
        return BackendResult(data=list(self._updates), error=self._error)


def make_update(package_id, source):
    return UpdateItem(package_id, package_id, "1.0", "1.1", source)


def test_excluded_items_are_not_passed_to_providers():
    arch = FakeProvider("arch")
    flatpak = FakeProvider("flatpak")
    updates = [
        make_update("firefox", "arch"),
        make_update("kdenlive", "arch"),
        make_update("gimp", "flatpak"),
    ]
    service = FakeService([arch, flatpak], updates)

    outcome = asyncio.run(apply_all_updates(service, exclude=["kdenlive"]))

    assert outcome.error is None
    assert set(outcome.handled) == {"firefox", "gimp"}
    assert arch.received == ["firefox"]
    assert flatpak.received == ["gimp"]


def test_provider_failure_is_reported_as_warning():
    class BrokenProvider(FakeProvider):
        async def apply_updates(self, items):
            raise RuntimeError("boom")
            yield ""

    broken = BrokenProvider("arch")
    service = FakeService([broken], [make_update("firefox", "arch")])
    outcome = asyncio.run(apply_all_updates(service))
    assert outcome.error is not None
    assert "boom" in outcome.errors[0]


def test_direct_service_method_used_when_available():
    class DirectService:
        def __init__(self):
            self.called_with = None

        async def apply_updates(self, exclude=()):
            self.called_with = tuple(exclude)
            return FakeResult(data=("firefox",), error=None)

    service = DirectService()
    outcome = asyncio.run(apply_all_updates(service, exclude=["gimp"]))
    assert service.called_with == ("gimp",)
    assert outcome.handled == ["firefox"]


def test_unpack_keeps_data_and_error():
    outcome = unpack(BackendResult(data=[1], error="partial"))
    assert outcome.data == [1]
    assert outcome.error == "partial"
    assert not outcome.ok
