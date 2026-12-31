// Demo for docs/Primitives/viewports.md. Everything is in deck.yaml and snippets.lua.

#include "slope.h"

using namespace slope;

DeckLoader deck;

int main(int argc, char** argv)
{
    deck.init("viewports", "deck.yaml", argc, argv);
    Latex::AddToPrefix("\\usepackage{libertine}");
    Latex::AddToPrefix("\\usepackage{libertinust1math}");
    deck.run();
    return 0;
}
