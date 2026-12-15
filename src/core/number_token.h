#pragma once

#include <string>
#include <string_view>

namespace plotconv {
	/// <summary>
	/// Verifies that "text" follows the JSON number grammar exactly.
	/// </summary>
	bool isJsonNumber(std::string_view text);

	/// <summary>
	/// Turns a number as written by the simulation program into text that is a valid JSON number with the same value.
	/// This includes: 
	///		- "D" exponent marker
	///		- missing exponent letter
	///		- leading "+"
	///		- missing leading zero
	///		- decimal point without digits
	/// </summary>
	bool toJsonNumber(std::string_view raw, std::string& out);

	/// <summary>
	/// Converts a token already accepted by toJsonNumber() to a double.
	/// </summary>
	/// <remarks> Used only for ranges and extremes, never for the values written to the JSON and relies on the default "C" locale. </remarks>
	double jsonNumberToDouble(const std::string& token);
}
