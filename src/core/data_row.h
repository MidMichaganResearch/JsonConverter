#pragma once

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace plotconv {
    /// <summary>
    /// Sets the properties of a data row.
    /// </summary>
    struct DataRow
    {
        std::vector<std::string> tokens;
        std::vector<double> values;

        std::vector<std::string_view> rawTokens;
    };

    /// <summary>
    /// Splits "line" into numbers and validates each one.
    /// </summary>
    /// <remarks> Of the expected number of columns, 0 accepts any count of at least one value. </remarks>
    std::string parseDataRow(std::string_view line, size_t expectedColumns, DataRow& row);

}
