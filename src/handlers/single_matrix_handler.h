#pragma once

#include <string_view>
#include <vector>

#include "handlers/type_handler.h"

namespace plotconv {
    /// <summary>
    /// Sets the description of one file type whose data is a single matrix, drawn as a static surface.
    /// Like MatrixFramesType, this is plain data.
    /// </summary>
    struct SingleMatrixType
    {
		// Titles for the X and Y axes.
        std::string_view fileKey;
        std::string_view xLabel;
        std::string_view yLabel;

		// Title for the Z axis and the color bar.
        std::string_view zLabel;
        std::string_view titleSuffixMarker;
    };

    /// <summary>
    /// Gets the table of supported single-matrix types.
    /// </summary>
    const std::vector<SingleMatrixType>& singleMatrixTypes();

    /// <summary>
    /// Generic handler driven by one SingleMatrixType.
    /// </summary>
	/// <remarks>
    /// The number of columns comes from the header's NODES value when it has one, otherwise from the first data row; every row must then have that many values.
    /// The number of rows is whatever the file contains.
	/// </remarks>
    class SingleMatrixHandler final : public TypeHandler
    {
    public:
        explicit SingleMatrixHandler(SingleMatrixType type);

        std::string_view name() const override;
        bool matches(std::string_view upperFileName) const override;
        ConversionResult convert(ConversionContext& context) const override;

    private:
        SingleMatrixType type_;
    };

}
