#pragma once

#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/Transformable.hpp>

#include <cmath>


namespace RenderHelper
{
    // SFML has no subpixel glyph positioning: a text drawn at a fractional
    // position is resampled by the linear texture filter and looks blurry.
    // Rounding the composed translation keeps the glyph quads on whole pixels.
    // Only valid for drawables without rotation or scaling, which is the case
    // for every label in the menu.
    inline sf::RenderStates snapTextToPixel(const sf::RenderStates &states,
        const sf::Transformable &text)
    {
        auto snapped = states;

        const auto anchor = text.getPosition() - text.getOrigin();
        const auto pos = snapped.transform.transformPoint(anchor);

        snapped.transform.translate(std::round(pos.x) - pos.x, std::round(pos.y) - pos.y);
        return snapped;
    }
}
