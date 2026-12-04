# --------------------------------------------------------------------------------------
# Copyright (c) 2013-2026, Nucleic Development Team.
#
# Distributed under the terms of the Modified BSD License.
#
# The full license is in the file LICENSE, distributed with this software.
# --------------------------------------------------------------------------------------
import gc
import sys
import weakref

import pytest

from kiwisolver import Constraint, Expression, Solver, Term, Variable, strength


@pytest.mark.skipif(
    sys.implementation.name != "cpython",
    reason="reference counts are a CPython implementation detail",
)
@pytest.mark.parametrize(
    "create",
    (
        lambda: Variable("foo"),
        lambda: Term(Variable("foo")),
        lambda: Expression(()),
        lambda: Constraint(Expression(()), "=="),
        lambda: Solver(),
        lambda: type(strength)(),
    ),
    ids=("Variable", "Term", "Expression", "Constraint", "Solver", "Strength"),
)
def test_instance_releases_its_type(create) -> None:
    """Freeing an instance must release the reference taken on its type."""
    cls = type(create())
    gc.collect()  # drop anything another test left for the collector
    before = sys.getrefcount(cls)

    instances = [create() for _ in range(10)]
    del instances
    gc.collect()

    assert sys.getrefcount(cls) == before


@pytest.mark.parametrize(
    "base, create",
    (
        (Variable, lambda cls: cls("foo")),
        (Term, lambda cls: cls(Variable("foo"))),
        (Expression, lambda cls: cls(())),
        (Constraint, lambda cls: cls(Expression(()), "==")),
        (Solver, lambda cls: cls()),
    ),
    ids=("Variable", "Term", "Expression", "Constraint", "Solver"),
)
def test_subclass_is_collected(base, create) -> None:
    """A subclass must stay collectable once its instances are gone."""
    sub = type("Sub" + base.__name__, (base,), {})
    ref = weakref.ref(sub)

    instance = create(sub)
    del instance, sub
    gc.collect()

    assert ref() is None
