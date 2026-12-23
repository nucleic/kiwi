/*-----------------------------------------------------------------------------
| Copyright (c) 2013-2026, Nucleic Development Team.
|
| Distributed under the terms of the Modified BSD License.
|
| The full license is in the file LICENSE, distributed with this software.
|----------------------------------------------------------------------------*/
#pragma once
#include <algorithm>


namespace kiwi
{

namespace strength
{

inline double create( double a, double b, double c, double w = 1.0 )
{
	double result = 0.0;
	// std::min and std::max return their first argument when the comparison
	// is unordered, so max sits inside min: a NaN then clamps to zero and
	// not to 1000, which would make it the strongest component there is.
	result += std::min( 1000.0, std::max( 0.0, a * w ) ) * 1000000.0;
	result += std::min( 1000.0, std::max( 0.0, b * w ) ) * 1000.0;
	result += std::min( 1000.0, std::max( 0.0, c * w ) );
	return result;
}


const double required = create( 1000.0, 1000.0, 1000.0 );

const double strong = create( 1.0, 0.0, 0.0 );

const double medium = create( 0.0, 1.0, 0.0 );

const double weak = create( 0.0, 0.0, 1.0 );


inline double clip( double value )
{
	// max inside min, as in create(), so a NaN clips to zero.
	return std::min( required, std::max( 0.0, value ) );
}

} // namespace strength

} // namespace kiwi
