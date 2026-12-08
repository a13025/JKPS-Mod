#include "../Headers/GfxParameter.hpp"
#include "../Headers/StringHelper.hpp"
#include "../Headers/ResourceHolder.hpp"
#include "../Headers/ParameterLine.hpp"
#include "../Headers/UiText.hpp"
#include "../Headers/RenderHelper.hpp"

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/RenderStates.hpp>

#include <cassert>
#include <cmath>


const sf::Color GfxParameter::defaultRectColor(120, 120, 120);
const sf::Color GfxParameter::defaultAimedRectColor(160, 160, 160);
const sf::Color GfxParameter::defaultSelectedRectColor(180, 180, 180);
const TextureHolder *GfxParameter::mTextures = nullptr;
const FontHolder *GfxParameter::mFonts = nullptr;

// All types, except Bool
GfxParameter::GfxParameter(const ParameterLine *parent, const std::string &str, unsigned n, sf::Vector2f rectSize)
: mParent(parent)
{
    assert(mTextures && mFonts);

    mRect.setSize(rectSize);
    mRect.setOrigin(mRect.getSize() / 2.f);
    mRect.setFillColor(defaultRectColor);

    mValText.setFont(mFonts->get(Fonts::Value));
    mValText.setString(UiText::sf(str));
    setupValPos();

    float distance = 80;
    setPosition(distance * static_cast<float>(n), 0);
}

// Bool type
GfxParameter::GfxParameter(const ParameterLine *parent, bool b)
: mParent(parent)
{
    mValText.setString(b ? "True" : "False");
    setRightTexture();
    mSprite.setOrigin(static_cast<sf::Vector2f>(mSprite.getTexture()->getSize()) / 2.f);
}

// Tab
GfxParameter::GfxParameter(const std::string &str, sf::Vector2f rectSize)
: mParent(nullptr)
{
    mRect.setSize(rectSize);
    mRect.setOrigin(rectSize / 2.f);
    mRect.setFillColor(defaultRectColor);

    mValText.setFont(mFonts->get(Fonts::Value));
    mValText.setString(UiText::sf(str));
    mValText.setCharacterSize(15);

    // Split the label into lines, so that every line can be centered separately.
    // A single text would keep every line but the first one left aligned.
    std::vector<std::string> lines;
    auto lineStart = 0ul;
    while (true)
    {
        const auto lineEnd = str.find('\n', lineStart);
        lines.emplace_back(str.substr(lineStart, lineEnd - lineStart));
        if (lineEnd == std::string::npos)
            break;
        lineStart = lineEnd + 1ul;
    }

    const auto lineSpacing = mValText.getFont()->getLineSpacing(mValText.getCharacterSize());
    auto y = 0.f;
    for (const auto &line : lines)
    {
        sf::Text text;
        text.setFont(*mValText.getFont());
        text.setString(UiText::sf(line));
        text.setCharacterSize(mValText.getCharacterSize());
        text.setFillColor(mValText.getFillColor());

        const auto bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width / 2.f, 0.f);
        text.setPosition(0.f, y);
        y += lineSpacing;

        mTabLines.push_back(std::move(text));
    }

    // Center the whole block using its visible bounds, not the font bounding box
    const auto firstBounds = mTabLines.front().getLocalBounds();
    const auto lastBounds = mTabLines.back().getLocalBounds();
    const auto top = mTabLines.front().getPosition().y + firstBounds.top;
    const auto bottom = mTabLines.back().getPosition().y + lastBounds.top + lastBounds.height;
    const auto shift = -(top + bottom) / 2.f;

    for (auto &line : mTabLines)
        line.move(0.f, shift);
}

GfxParameter::GfxParameter(const ParameterLine *parent)
: mParent(parent)
{
    mSprite.setTexture(mTextures->get(Textures::Refresh));
    mSprite.setOrigin(static_cast<sf::Vector2f>(mSprite.getTexture()->getSize()) / 2.f);
}

void GfxParameter::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    states.transform *= getTransform();

    if (mRect.getSize().x != 0)
    {
        target.draw(mRect, states);
        if (!mTabLines.empty())
        {
            for (const auto &line : mTabLines)
                target.draw(line, RenderHelper::snapTextToPixel(states, line));
        }
        else
        {
            target.draw(mValText, RenderHelper::snapTextToPixel(states, mValText));
        }
    }
    else
    {
        target.draw(mSprite, states);
    }
}

void GfxParameter::setupValPos()
{
    mValText.setCharacterSize(20);
    mValText.setOrigin(
        mValText.getLocalBounds().left + mValText.getLocalBounds().width  / 2,
        mValText.getLocalBounds().top  + mValText.getLocalBounds().height / 2);
}


float GfxParameter::getPosX()
{
    float maxValues = 4.f, valRectWidth = 70.f, distBetweenEdges = 10.f, distBetweenOrigins = 80.f;
    return distBetweenOrigins * (maxValues - 1) + valRectWidth / 2 + distBetweenEdges;
}

bool GfxParameter::contains(sf::Vector2f v2) const
{
    return getGlobalBounds().contains(v2);
}

sf::FloatRect GfxParameter::getGlobalBounds() const
{
    const sf::Vector2f size(mValText.getFont() ? 
        mRect.getSize() : sf::Vector2f(mSprite.getTexture()->getSize()));
    return { getGlobalPosition() - size / 2.f, size };
}

sf::Vector2f GfxParameter::getGlobalPosition() const
{
    return getPosition() + (mParent ? mParent->getPosition() : sf::Vector2f(0,0));
}

void GfxParameter::setInverseMark()
{
    setRightTexture();
}

void GfxParameter::setRightTexture()
{
    assert(mTextures);
    std::string str = static_cast<std::string>(mValText.getString());
    if (str == "True" || str == "true" || str == "TRUE")
        mSprite.setTexture(mTextures->get(Textures::vMark));
    else
        mSprite.setTexture(mTextures->get(Textures::xMark));
}
