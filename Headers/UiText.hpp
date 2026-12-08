#pragma once

#include <SFML/System/String.hpp>

#include <string>


namespace UiText
{
    // Translates an English UI string into Chinese. Returns the original string 
    // when it has no translation or when no CJK font could be loaded.
    std::string tr(const std::string &english);

    // Returns the Chinese label when a CJK font is loaded, otherwise the English one.
    const char *pick(const char *english, const char *chinese);

    // Builds an SFML string from UTF-8 encoded text.
    sf::String sf(const std::string &utf8);

    void setCjkAvailable(bool available);
    bool cjkAvailable();
}
