/*-----------------------------------------------------------------------------
| Copyright (c) 2013-2026, Nucleic Development Team.
|
| Distributed under the terms of the Modified BSD License.
|
| The full license is in the file LICENSE, distributed with this software.
|----------------------------------------------------------------------------*/
#pragma once
#include <algorithm>
#include <cmath>
#include <exception>


namespace kiwi
{

// This lives here rather than in errors.h because errors.h includes
// constraint.h, which needs strength::clip.
class BadStrength : public std::exception
{

public:
	BadStrength() {}

	~BadStrength() noexcept {}

	const char *what() const noexcept
	{
		return "A strength cannot be built from a NaN.";
	}
};

namespace strength
{

inline double create( double a, double b, double c, double w = 1.0 )
{
	// A NaN cannot be clamped into the range: it compares unordered with both
	// ends, so std::min and std::max would return their first argument and let
	// it through as the strongest component there is.
	const double wa = a * w;
	const double wb = b * w;
	const double wc = c * w;
	if( std::isnan( wa ) || std::isnan( wb ) || std::isnan( wc ) )
		throw BadStrength();
	double result = 0.0;
	result += std::max( 0.0, std::min( 1000.0, wa ) ) * 1000000.0;
	result += std::max( 0.0, std::min( 1000.0, wb ) ) * 1000.0;
	result += std::max( 0.0, std::min( 1000.0, wc ) );
	return result;
}


const double required = create( 1000.0, 1000.0, 1000.0 );

const double strong = create( 1.0, 0.0, 0.0 );

const double medium = create( 0.0, 1.0, 0.0 );

const double weak = create( 0.0, 0.0, 1.0 );


inline double clip( double value )
{
	if( std::isnan( value ) )
		throw BadStrength();
	return std::max( 0.0, std::min( required, value ) );
}

} // namespace strength

} // namespace kiwi
