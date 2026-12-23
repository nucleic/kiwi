/*-----------------------------------------------------------------------------
| Copyright (c) 2013-2026, Nucleic Development Team.
|
| Distributed under the terms of the Modified BSD License.
|
| The full license is in the file LICENSE, distributed with this software.
|----------------------------------------------------------------------------*/

#include <gtest/gtest.h>
#include <limits>
#include <kiwi/kiwi.h>

using namespace kiwi;

// Test accessing predefined strengths
TEST(StrengthTest, AccessingPredefinedStrength) {
    EXPECT_LT(strength::weak, strength::medium);
    EXPECT_LT(strength::medium, strength::strong);
    EXPECT_LT(strength::strong, strength::required);
}

// Test creating strength from constituent values
TEST(StrengthTest, CreatingStrength) {
    EXPECT_LT(strength::create(0, 0, 1), strength::create(0, 1, 0));
    EXPECT_LT(strength::create(0, 1, 0), strength::create(1, 0, 0));
    EXPECT_LT(strength::create(1, 0, 0, 1), strength::create(1, 0, 0, 4));
}

// Test that a strength which does not compare with the range ends is rejected
TEST(StrengthTest, NaNStrength) {
    const double nan_value = std::numeric_limits<double>::quiet_NaN();
    const double inf_value = std::numeric_limits<double>::infinity();

    EXPECT_THROW(strength::create(1, 0, 0, nan_value), BadStrength);
    EXPECT_THROW(strength::create(nan_value, 0, 0), BadStrength);
    EXPECT_THROW(strength::create(inf_value, 0, 0, 0), BadStrength);
    EXPECT_THROW(strength::clip(nan_value), BadStrength);

    Variable v("foo");
    EXPECT_THROW(Constraint(v + 1, RelationalOperator::OP_EQ, nan_value),
                 BadStrength);

    // finite values still clamp to the ends of the range
    EXPECT_EQ(strength::clip(-1.0), 0.0);
    EXPECT_EQ(strength::clip(strength::required + 1.0), strength::required);
    EXPECT_EQ(strength::create(2000, 0, 0), strength::create(1000, 0, 0));
}
