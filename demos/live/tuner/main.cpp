#include "slope.h"

using namespace slope;

DeckLoader deck;

int main(int argc, char** argv) {
    deck.init("tuner", "deck.yaml", argc, argv);

    // a point to drag in 3D, a list and a color picker
    Params::AddVec("handle", vec(0, -0.7, 0.18));
    Params::AddEnum("falloff", {"linear", "smooth"}, "linear");
    Color color("color", ColorType(0.88, 0.45, 0.27, 1));

    auto spot = Mesh::Add("spot.obj");
    spot->setColor(color);
    auto deform = Snippet::fn<vec(vec)>("deform");
    spot->updater = [=](TimeObject t) {
        spot->pc->updateVertexPositions(spot->eval(deform));
    };

    deck.registerObject("spot", spot);
    deck.run();
    return 0;
}
