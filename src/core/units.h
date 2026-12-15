#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "core/file_header.h"

namespace plotconv {
    /// <summary>
    /// Converts a unit as the raw files write it to its technical symbol.
    /// </summary>
    /// <remarks> A unit not in the table is returned trimmed, as written. </remarks>
    std::string displayUnits(std::string_view rawUnits);

    /// <summary>
    /// Adds text after every tick number and hover value: " psi", or "°" with no space.
    /// </summary>
    /// <remarks> Empty when there are no units. </remarks>
    std::string tickSuffix(std::string_view displayUnits);

    /// <summary>
    /// Obtains the units of the plotted values, from the header's UNITS line and ready to display.
    /// </summary>
    std::string valueUnits(const FileHeader& header, std::vector<std::string>& warnings);

}
