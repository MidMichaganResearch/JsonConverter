#pragma once

#include <cstddef>
#include <string>

#include "core/json_writer.h"
#include "plotly/axis_range.h"

namespace plotconv {
    /// <summary>
    /// Sets the serialized value arrays of one frame of a 3D point plot.
    /// </summary>
    struct PointValues
    {
        std::string x;
        std::string y;
        std::string z;
        std::string color;
    };

    /// <summary>
    /// Sets everything needed to draw an animated 3D point plot, including the points of every frame joined by a line,
    /// colored by a fourth value, with play/stop buttons and a slider.
    /// </summary>
    struct PointFigure
    {
		// Title, axis labels of the plot and the units of the color value.
        std::string title;
        std::string xLabel;
        std::string yLabel;
        std::string zLabel;
        std::string coordinateUnits;
        std::string colorLabel;
        std::string colorUnits;

		// Range of the axes and the color value.
        AxisRange xRange;
        AxisRange yRange;
        AxisRange zRange;

		// Range of the color values.
        std::string colorMinToken;
        std::string colorMaxToken;

		// Frame data of the plot, including the first frame and the JSON of all frames.
        PointValues firstFrame;
        std::string framesJson;
        size_t frameCount = 0;
        std::string sliderPrefix;
    };

    /// <summary>
    /// Writes the complete 3D point plot file: {"data": [...], "layout": {...}, "frames": [...]}.
    /// </summary>
    void writePointFigure(JsonWriter& writer, const PointFigure& figure);

    /// <summary>
	/// Writes one entry of the "frames" array, naming it f and the given index.
    /// </summary>
    void writePointFrame(JsonWriter& writer, size_t index, const PointValues& values);

}
