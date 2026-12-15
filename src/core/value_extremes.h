#pragma once

#include <string>

namespace plotconv {

/// <summary>
/// Tracks the smallest and largest value seen, together with the exact raw token each one came from, so the JSON can quote them without any rounding.
/// </summary>
class ValueExtremes
{
    public:
        /// <summary>
		/// Adds a new value and its corresponding token to the extremes tracker.
        /// </summary>
        void add(double value, const std::string& token)
        {
			// Verifies that the token is a valid representation of the value.
            if (!hasValues_)
            {
                min_ = max_ = value;
                minToken_ = maxToken_ = token;
                hasValues_ = true;
                return;
            }

			// Verifies that the values is less than the current minimum.
            if (value < min_)
            {
                min_ = value;
                minToken_ = token;
            }

			// Verifies that the values is greater than the current maximum.
            if (value > max_)
            {
                max_ = value;
                maxToken_ = token;
            }
        }

        // Merges the extremes to generate a range of values.
        void merge(const ValueExtremes& other)
        {
            if (!other.hasValues_)
            {
                return;
            }
            add(other.min_, other.minToken_);
            add(other.max_, other.maxToken_);
        }

		// Indicates that the values are empty and no extremes have been recorded.
        bool empty() const { return !hasValues_; }

		// Returns the minimum and maximum values and their corresponding tokens.
        double min() const { return min_; }
        double max() const { return max_; }
        const std::string& minToken() const { return minToken_; }
        const std::string& maxToken() const { return maxToken_; }

    private:
        bool hasValues_ = false;
        double min_ = 0.0;
        double max_ = 0.0;
        std::string minToken_;
        std::string maxToken_;
    };

}
