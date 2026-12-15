#pragma once

#include <filesystem>

#include "core/conversion_result.h"

namespace plotconv {
	/// <summary>
	/// Converts one raw simulation file into Plotly JSON.
	/// </summary>
	/// <remarks>
	/// The file type is chosen from the file name and the parameters (node count and conformance flag) are read from the header.
	/// </remarks>
	ConversionResult convertFile(const std::filesystem::path& inputPath);
}
