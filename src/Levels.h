#pragma once

#include <SFML/Graphics/Color.hpp>
#include <array>
#include <string_view>

// Each level is a grid of bricks, top row first. A letter is a brick of
// that colour and a dot is a gap:
//   R red, O orange, Y yellow, G green, B blue, P purple
// Higher rows are worth more points.
constexpr int levelRows = 6;
constexpr int levelColumns = 10;

using Layout = std::array<std::string_view, levelRows>;

constexpr std::array<Layout, 3> levels = { {
    {
        "RRRRRRRRRR",
        "OOOOOOOOOO",
        "YYYYYYYYYY",
        "GGGGGGGGGG",
        "BBBBBBBBBB",
        "PPPPPPPPPP",
    },
    {
        "....RR....",
        "...OOOO...",
        "..YYYYYY..",
        ".GGGGGGGG.",
        "BBBBBBBBBB",
        "PPPPPPPPPP",
    },
    {
        "RRR.RR.RRR",
        "OOO.OO.OOO",
        "Y.YYYYYY.Y",
        "G.GGGGGG.G",
        "BBBB..BBBB",
        "P.P.PP.P.P",
    },
} };

struct BrickStyle
{
    sf::Color color;
    int points = 0;
};

// The colour and points of a brick letter. A dot or any other character
// has no points and means there is no brick.
BrickStyle StyleFor(char letter);
