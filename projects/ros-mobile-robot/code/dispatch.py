"""Sequential goal dispatch, extracted from the indoor navigation workflow."""

from dataclasses import dataclass
from typing import Callable, Iterable


@dataclass(frozen=True)
class Pose:
    x_m: float
    y_m: float
    yaw_deg: float


@dataclass(frozen=True)
class Outcome:
    goal: int
    status: str


def dispatch(
    poses: Iterable[Pose],
    execute: Callable[[Pose, float], str],
    timeout_s: float = 60.0,
    report: Callable[[Outcome], None] = print,
) -> bool:
    """Send each goal after its predecessor succeeds. Stop on failure or timeout."""
    if timeout_s <= 0:
        raise ValueError("timeout must be positive")
    for index, pose in enumerate(poses, start=1):
        status = execute(pose, timeout_s)
        report(Outcome(index, status))
        if status != "succeeded":
            return False
    return True
