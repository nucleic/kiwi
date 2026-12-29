# --------------------------------------------------------------------------------------
# Copyright (c) 2014-2024,, Nucleic Development Team.
#
# Distributed under the terms of the Modified BSD License.
#
# The full license is in the file LICENSE, distributed with this software.
# --------------------------------------------------------------------------------------
import pytest

from kiwisolver import Constraint, Variable, strength


def test_accessing_predefined_strength() -> None:
    """Test getting the default values for the strength."""
    assert strength.weak < strength.medium
    assert strength.medium < strength.strong
    assert strength.strong < strength.required


def test_creating_strength() -> None:
    """Test creating strength from constituent values."""
    assert strength.create(0, 0, 1) < strength.create(0, 1, 0)
    assert strength.create(0, 1, 0) < strength.create(1, 0, 0)
    assert strength.create(1, 0, 0, 1) < strength.create(1, 0, 0, 4)

    with pytest.raises(TypeError):
        strength.create("", "", "")  # type: ignore


def test_creating_strength_from_nan() -> None:
    """Test that a NaN cannot be turned into a strength."""
    nan = float("nan")
    with pytest.raises(ValueError):
        strength.create(1, 0, 0, nan)
    with pytest.raises(ValueError):
        strength.create(nan, 0, 0)
    with pytest.raises(ValueError):
        Constraint(Variable("foo") + 1, "==", nan)
