#pragma once

#include <optional>
#include <string>
#include <vector>

#include "core/line_reader.h"

namespace plotconv {
    /// <summary>
    /// Stores configuration values for a simulation.
    /// </summary>
	/// <remarks> Fields are matched by the start of their name (some files truncate or decorate them), so a header with or without RPM reads correctly. </remarks>
    struct SimulationParameters
    {
        int nodes = 0;
        std::optional<double> timestepSeconds;
        std::optional<double> rpm;
        std::optional<int> stepsPerOutput;
        std::optional<bool> conformance;
    };

    /// <summary>
    /// Stores metadata for a file.
    /// </summary>
    struct FileHeader
    {
        std::string title;
        std::string units;
        std::vector<std::string> lines;
        std::optional<SimulationParameters> parameters;
    };

    /// <summary>
    /// Reads the header and leaves "reader" positioned at the first data line.
    /// </summary>
    /// <remarks> 
    /// The header ends at the first line made only of numbers.
    /// If the line before it starts with "NODES", that numeric line is the parameter line and is consumed;
    /// otherwise it already is data and is handed back to the reader.
    /// Header length therefore does not need to be known in advance.
    /// </remarks>
    bool readFileHeader(LineReader& reader, FileHeader& header, std::string& error);
}
