// Demo for docs/Primitives/Mesh.md.

#include "slope.h"

using namespace slope;

DeckLoader deck;

int main(int argc, char** argv)
{
    deck.init("mesh", "deck.yaml", argc, argv);

    auto bunny = Mesh::Add("bunny.obj");
    bunny->normalize();
    vecs V = bunny->getVertices(); // the positions at rest
    bunny->updater = [bunny, V](TimeObject t) {
        vecs X = V;
        for (auto& x : X)
            x(1) *= 1 + 0.2 * std::sin(t.from_begin * M_PI / 2);
        bunny->updateMesh(X);
    };
    deck.registerObject("bunny", bunny);

    Vec height = bunny->eval([](const vec& x) { return x(1); });
    deck.registerObject("height", MeshScalarField::Add(bunny, "height", height));

    deck.run();
    return 0;
}
