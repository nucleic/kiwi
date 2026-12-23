# --------------------------------------------------------------------------------------
# Copyright (c) 2014-2024,, Nucleic Development Team.
#
# Distributed under the terms of the Modified BSD License.
#
# The full license is in the file LICENSE, distributed with this software.
# --------------------------------------------------------------------------------------
import pytest

from kiwisolver import strength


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
    """Test that a NaN weight does not create the required strength."""
    nan = float("nan")
    assert strength.create(1, 0, 0, nan) == 0
    assert strength.create(nan, 0, 0) == 0
