#pragma once

#include <cstddef>
#include <string>

#include "core/json_writer.h"
#include "plotly/axis_range.h"

namespace plotconv {
    /// <summary>
    /// Sets everything needed to draw an animated 3D surface, including one matrix per frame, with play/stop buttons and a slider.
    /// </summary>
    struct SurfaceFigure
    {
		// Title and axis labels for the figure.
        std::string title;
        std::string xLabel;
        std::string yLabel;
        std::string zLabel;
		std::string zUnits;

		// Axis ranges for the figure.
        AxisRange xRange;
        AxisRange yRange;
        AxisRange zRange;

		// Color scale for the surface.
        std::string colorMinToken;
        std::string colorMaxToken;

		// Frame data for the surface animation.
        std::string firstFrameZ;
        std::string framesJson;
        size_t frameCount = 0;
        std::string sliderPrefix;
    };

    /// Writes the complete plot figure: {"data": [...], "layout": {...}, "frames": [...]}. 
    void writeSurfaceFigure(JsonWriter& writer, const SurfaceFigure& surface);
}
