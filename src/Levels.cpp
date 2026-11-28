#include "Levels.h"

BrickStyle StyleFor(char letter)
{
    switch (letter)
    {
    case 'R': return { sf::Color(231, 76, 60), 60 };
    case 'O': return { sf::Color(230, 126, 34), 50 };
    case 'Y': return { sf::Color(241, 196, 15), 40 };
    case 'G': return { sf::Color(46, 204, 113), 30 };
    case 'B': return { sf::Color(52, 152, 219), 20 };
    case 'P': return { sf::Color(155, 89, 182), 10 };
    default:  return {};
    }
}
