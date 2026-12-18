#pragma once

#include <algorithm>
#include <cmath>

namespace TouchGeometry
{
    struct Size
    {
        float width = 0.0f;
        float height = 0.0f;
        bool Valid() const { return width > 0.0f && height > 0.0f; }
    };

    // SDL can briefly report portrait bounds while iOS shows the app switcher.
    // The game is landscape-only: derive the logical aspect ratio from the
    // swap chain so drawing and normalized touch coordinates share a geometry.
    inline Size LandscapeSize(int windowWidth, int windowHeight,
                              float renderWidth, float renderHeight,
                              float previousWidth = 0.0f)
    {
        if (!std::isfinite(renderWidth) || !std::isfinite(renderHeight) ||
            renderHeight <= 0.0f || renderWidth <= renderHeight)
            return {};

        const float width = windowWidth > 0 && windowHeight > 0
            ? float(std::max(windowWidth, windowHeight)) : previousWidth;
        if (!std::isfinite(width) || width <= 0.0f)
            return {};

        const float height = width * (renderHeight / renderWidth);
        if (!std::isfinite(height) || height <= 0.0f)
            return {};

        return { width, height };
    }
}
