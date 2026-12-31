// Demo for docs/Primitives/colors.md. Everything is in deck.yaml and snippets.lua.

#include "slope.h"

using namespace slope;

DeckLoader deck;

int main(int argc, char** argv)
{
    deck.init("colors", "deck.yaml", argc, argv);
    deck.run();
    return 0;
}
