#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace plotconv {
	// Removes leading and trailing whitespace.
	std::string_view trim(std::string_view text);

	// Converts to ASCII upper-case copy (file names and headers are plain ASCII).
	std::string toUpper(std::string_view text);

	// Verifies that "text" starts with "prefix", and returns the remainder of "text" after the prefix.
	bool startsWith(std::string_view text, std::string_view prefix);

	// Splits "line" into tokens separated by spaces, tabs or commas, skipping empty ones (so a trailing comma is harmless).
	// The tokens point into `line`, which must outlive them.
	void splitTokens(std::string_view line, std::vector<std::string_view>& tokens);

	// Splits on commas only, so names such as "TIMESTEP (s)" stay in one piece.
	// Every piece is trimmed. 
	std::vector<std::string> splitOnCommas(std::string_view line);

	// Converts a string to title case, where the first letter of each word is upper-case and the rest are lower-case.
	std::string toTitleCase(std::string_view text);

	// Combines a label and units into a single string, e.g. "TIMESTEP" and "(s)" become "TIMESTEP (s)".
	std::string labelWithUnits(std::string_view label, std::string_view units);
}
