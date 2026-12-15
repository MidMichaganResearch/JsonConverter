#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace plotconv {
    /// <summary>
    /// Minimal streaming JSON writer.
    /// </summary>
    /// <remarks> It owns the punctuation (commas, colons, quotes, escaping) so that callers only describe structure. </remark>
    class JsonWriter
    {
        public:
			// Initializes the writer.
            explicit JsonWriter(std::string& output);

			// Starts a object or array. Must be followed by exactly one value, which may be another object or array.
            void beginObject();
            void endObject();
            void beginArray();
            void endArray();

            // Starts a member of the current object. Must be followed by exactly one value.
            void key(std::string_view name);

            // Quoted and escaped. Non-ASCII text is written as \uXXXX so the output is pure ASCII.
            void writeString(std::string_view text);
            void writeBool(bool value);
            void writeNull();
            void writeInteger(long long value);

            // Computed value, written with the fewest digits that read back as the same double.
            void writeNumber(double value);

            // Copies a number making sure it's as precise as possible.
            void writeNumberToken(std::string_view token);

            // Inserts already-serialized JSON (a value) as is.
            void writeRaw(std::string_view json);

			// Verifies that the JSON is complete (all objects and arrays closed, no pending keys).
            bool isComplete() const;

        private:
            struct Level
            {
                bool isObject;
                bool hasItems;
            };

            void beforeValue();
            void writeQuoted(std::string_view text);

            std::string& out_;
            std::vector<Level> stack_;
            bool keyPending_ = false;
            bool rootWritten_ = false;
        };

    }
