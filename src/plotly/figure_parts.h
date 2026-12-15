#pragma once

#include <cstddef>
#include <string>
#include <string_view>

#include "core/json_writer.h"
#include "plotly/axis_range.h"

namespace plotconv {
    /// <summary>
    /// Sets the placement of the play and stop buttons under the plot. Each figure type keeps its own placement.
    /// </summary>
    struct ButtonsPlacement
    {
        double y = 0.0;
        int topPadding = 35;
        std::string_view xAnchor;
    };

    /// <summary>
    /// Sets the properties of one axis of the 3D scene: its title, the units shown after its numbers and its fixed range.
    /// </summary>
    struct SceneAxis
    {
        std::string label;
        std::string units;
        AxisRange range;
    };


    /// <summary>
	/// Writes the title of a plot to the JSON writer.
    /// </summary>
    void writeTitle(JsonWriter& w, const std::string& text);

    /// <summary>
	/// Writes the units of a plot axis to the JSON writer, which are shown after the numbers on the axis and in the hover information.
    /// </summary>
    void writeTickSuffix(JsonWriter& w, const std::string& units);

    /// <summary>
    /// Writes the 3D scene shared by the surface and point plots, which includes the camera, the three axes with fixed ranges, and a 1:1:1 aspect.
    /// </summary>
    void writeScene(JsonWriter& w, const SceneAxis& x, const SceneAxis& y, const SceneAxis& z);

    /// <summary>
    /// Writes the play and stop buttons of an animated plot.
    /// </summary>
    void writePlayStopButtons(JsonWriter& w, const ButtonsPlacement& placement);

    /// <summary>
    /// Writes the slider of an animated plot, with one step per frame.
    /// </summary>
    void writeSlider(JsonWriter& w, size_t frameCount, const std::string& prefix, int topPadding);

}
