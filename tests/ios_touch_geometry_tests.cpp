#include "../UnleashedRecomp/ui/touch_geometry.h"
#include <cassert>
#include <cmath>
#include <limits>
#include <iostream>

int main()
{
    const auto normal = TouchGeometry::LandscapeSize(874, 402, 2622, 1206);
    const auto transientPortrait = TouchGeometry::LandscapeSize(402, 874, 2622, 1206);
    assert(normal.Valid() && transientPortrait.Valid());
    assert(normal.width == transientPortrait.width);
    assert(std::abs(normal.height - transientPortrait.height) < 0.01f);
    assert(std::abs(transientPortrait.height - 402.0f) < 0.01f);
    const float scale = 2622.0f / transientPortrait.width;
    // The existing EDIT button has height 0.112 of the layout, not 0.112
    // of a portrait window stretched using the landscape width scale.
    assert(std::abs(0.112f * transientPortrait.height * scale - 135.072f) < 0.01f);
    assert(!TouchGeometry::LandscapeSize(402, 874, 1206, 2622).Valid());
    assert(!TouchGeometry::LandscapeSize(0, 0, 2622, 1206).Valid());
    assert(TouchGeometry::LandscapeSize(0, 0, 2622, 1206, 874).Valid());
    assert(!TouchGeometry::LandscapeSize(874, 402, std::numeric_limits<float>::quiet_NaN(), 1206).Valid());
    std::cout << "Portrait SDL bounds / landscape renderer regression passed\n";
}
