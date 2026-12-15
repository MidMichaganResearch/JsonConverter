#pragma once

#include <cstddef>
#include <istream>
#include <string>
#include <utility>

namespace plotconv {
    /// <summary>
    /// Reads a text file line by line, tracking line numbers for error messages.
    /// </summary>
    /// <remarks>
    /// Handles Windows line endings, and lets the header reader hand back the first data line it had to look at, so the file is still read only once.
    /// </remarks>
    class LineReader
    {
        public:
            explicit LineReader(std::istream& input) : input_(input) {}

            // Reads the next line.
            bool next(std::string& line)
            {
				// Verifies if there is a pending line to return to.
                if (hasPending_)
                {
                    line = std::move(pending_);
                    hasPending_ = false;
                    ++lineNumber_;
                    return true;
                }

				// Verifies if the input stream is still valid and reads the next line.
                if (!std::getline(input_, line))
                {
                    return false;
                }

				// Verifies if the line ends with a carriage return character and removes it if present.
                if (!line.empty() && line.back() == '\r')
                {
                    line.pop_back();
                }

                ++lineNumber_;
                return true;
            }

            // Returns the line most recently read so that next() yields it again.
            void pushBack(std::string line)
            {
                pending_ = std::move(line);
                hasPending_ = true;
                --lineNumber_;
            }

            // Returns the 1-based number of the line most recently returned by next().
            size_t lineNumber() const { return lineNumber_; }

        private:
            std::istream& input_;
            std::string pending_;
            bool hasPending_ = false;
            size_t lineNumber_ = 0;
        };
    }
