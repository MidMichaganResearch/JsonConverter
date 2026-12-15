#include "core/units.h"

#include "core/text_utils.h"

namespace plotconv {

    namespace {
		// Sets the symbol shown for each unit the raw files write.
        struct UnitSymbol
        {
            std::string_view raw;
            std::string_view symbol;
        };

		// Table of units and their corresponding symbols.
        constexpr UnitSymbol kUnitSymbols[] = {
            {"PSI",      "psi"},
            {"KPA",      "kPa"},
            {"UM",       "\xC2\xB5m"},
            {"IN",       "in"},
            {"INCHES",   "in"},
            {"IN2",      "in\xC2\xB2"},
            {"IN/S2",    "in/s\xC2\xB2"},
            {"LBM",      "lbm"},
            {"LBM/S",    "lbm/s"},
            {"N",        "N"},
            {"INCH-LBS", "in\xC2\xB7lbf"},
            {"DEG",      "\xC2\xB0"},
            {"DEGREE",   "\xC2\xB0"},
            {"DEGREES",  "\xC2\xB0"},
        };

        constexpr std::string_view kDegreeSign = "\xC2\xB0";
    }

    /// <summary>
    /// Converts a unit as the raw files write it to the symbol shown in the plot.
    /// </summary>
    /// <param name="rawUnits"> The unit as written in the raw file. </param>
    std::string displayUnits(std::string_view rawUnits)
    {
		// Trims whitespace from the input string and converts it to uppercase for comparison.
        const std::string_view units = trim(rawUnits);
        const std::string upper = toUpper(units);

		// Iterates through the table, looking for the unit written in any case.
        for (const UnitSymbol& unit : kUnitSymbols)
        {
            if (upper == unit.raw)
            {
                return std::string(unit.symbol);
            }
        }
        return std::string(units);
    }

    /// <summary>
    /// Builds the text Plotly adds after every tick number and hover value.
    /// </summary>
    /// <remarks> A space separates the number from the unit, except for the degree sign. </remarks>
    /// <param name="displayUnits"> The unit as shown in the plot. </param>
    std::string tickSuffix(std::string_view displayUnits)
    {
		// Verifies if the display units string is empty.
        if (displayUnits.empty())
        {
            return {};
        }
		// Verifies if the display units string is the degree sign.
        if (displayUnits == kDegreeSign)
        {
            return std::string(displayUnits);
        }
        return " " + std::string(displayUnits);
    }

    /// <summary>
    /// Obtains the units of the plotted values from the header's UNITS line.
    /// </summary>
    /// <param name="header"> The file header. </param>
    /// <param name="warnings"> The conversion warnings, extended when the header has no UNITS line. </param>
    std::string valueUnits(const FileHeader& header, std::vector<std::string>& warnings)
    {
		// Verifies if the header has no UNITS line and adds a warning if necessary.
        if (header.units.empty())
        {
            warnings.push_back("the header has no UNITS line; the values are shown without units");
            return {};
        }
        return displayUnits(header.units);
    }

}
