#pragma once

#include <string>
#include <utility>
#include <vector>

namespace plotconv {
    /// <summary>
	/// Status of a conversion attempt.
    /// </summary>
    enum class ConversionStatus
    {
        Ok,
        UnsupportedFile,
        Error
    };

	/// <summary>
    /// Generates a result based on the outcome of converting one raw file.
	/// </summary>
	/// <remarks>
    /// The library never prints and never lets an exception escape: everything the caller needs to know is in this object.
	/// </remarks>
    struct ConversionResult
    {
		// Sets the status, the JSON, and the message to indicate success, unsupported file, or error.
        ConversionStatus status = ConversionStatus::Error;
        std::string json;
        std::string message;
        std::vector<std::string> warnings;

		// Verifies that the conversion was successful.
        bool ok() const { return status == ConversionStatus::Ok; }

		// Creates a successful result with the given JSON and optional warnings.
        static ConversionResult success(std::string json, std::vector<std::string> warnings = {})
        {
            ConversionResult result;
            result.status = ConversionStatus::Ok;
            result.json = std::move(json);
            result.warnings = std::move(warnings);
            return result;
        }

		// Creates a result indicating that the file is unsupported, with an optional message.
        static ConversionResult unsupported(std::string message)
        {
            ConversionResult result;
            result.status = ConversionStatus::UnsupportedFile;
            result.message = std::move(message);
            return result;
        }

		// Creates a result indicating that an error occurred, with a message.
        static ConversionResult error(std::string message)
        {
            ConversionResult result;
            result.status = ConversionStatus::Error;
            result.message = std::move(message);
            return result;
        }
    };
}
