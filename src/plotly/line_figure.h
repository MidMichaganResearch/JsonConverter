#pragma once

#include <string>
#include <vector>

#include "core/json_writer.h"

namespace plotconv {
    /// <summary>
    /// Sets everything needed to draw a 2D line plot, including several series sharing the same x values. 
    /// </summary>
    struct LineFigure
    {
        // Title and axis labels.
        std::string title;
        std::string xLabel;
        std::string xUnits;
        std::string yLabel;
        std::string yUnits;

		// Series of data, each with a name and a list of y values. The x values are shared by all series.
        std::string xValues;
        std::vector<std::string> seriesNames;
        std::vector<std::string> yValues;
    };

    /// <summary>
    /// Writes the complete line plot file: {"data": [...], "layout": {...}}.
    /// </summary>
    void writeLineFigure(JsonWriter& writer, const LineFigure& figure);
}