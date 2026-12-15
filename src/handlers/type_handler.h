#pragma once

#include <filesystem>
#include <string_view>

#include "core/conversion_result.h"
#include "core/file_header.h"
#include "core/line_reader.h"

namespace plotconv {
    /// <summary>
	/// Sets the file's header and the reader positioned at the first data line, to the handler that will convert the file's data to Plotly JSON.
    /// </summary>
    struct ConversionContext
    {
        const std::filesystem::path& path;
        const FileHeader& header;
        LineReader& reader;
    };

    /// <summary>
	/// Class used to convert one file type to Plotly JSON. 
    /// Each supported file type has a TypeHandler that knows how to read its header and data, validate it,
    /// and produce the finished JSON, which allows for aditional handlers to be added without modifying the others.
    /// </summary>
    class TypeHandler
    {
    public:
        // Destructor of the class.
        virtual ~TypeHandler() = default;

        // Returns the short name for diagnostics.
        virtual std::string_view name() const = 0;

		// Verifies that the file name matches a supported plot type.
        virtual bool matches(std::string_view upperFileName) const = 0;

        // Reads the data and produces the finished Plotly JSON. Must not write anything until the whole file has been validated.
        virtual ConversionResult convert(ConversionContext& context) const = 0;
    };
}  
