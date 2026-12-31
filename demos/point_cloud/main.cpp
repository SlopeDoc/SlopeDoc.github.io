// Demo for docs/Primitives/point_cloud.md. Everything is in deck.yaml and snippets.lua.

#include "slope.h"

using namespace slope;

DeckLoader deck;

int main(int argc, char** argv)
{
    deck.init("point_cloud", "deck.yaml", argc, argv);
    deck.run();
    return 0;
}
