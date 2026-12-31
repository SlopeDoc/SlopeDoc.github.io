// Demo for the front page, docs/index.md. The bunny is computed here, the rest is in deck.yaml and snippets.lua.

#include "slope.h"
#include "polyscope/surface_mesh.h"
#include <Eigen/Sparse>

using namespace slope;
using SMat = Eigen::SparseMatrix<double>;
using Solver = Eigen::SimplicialLDLT<SMat>;

DeckLoader deck;

// Mesh operators, the cotangent Laplacian L is positive.
struct Geometry {
    vecs V;
    std::vector<std::array<int, 3>> F;
    SMat L, M;
    double edge = 0; // mean length

    Geometry(const vecs& V, const Faces& faces) : V(V), L(V.size(), V.size()), M(V.size(), V.size()) {
        std::vector<Eigen::Triplet<double>> l, m;
        for (const auto& f : faces) {
            F.push_back({int(f[0]), int(f[1]), int(f[2])});
            const double area = normal(F.back()).norm() / 2;
            for (int k = 0; k < 3; k++) {
                const int i = F.back()[k], j = F.back()[(k + 1) % 3], o = F.back()[(k + 2) % 3];
                const vec a = V[i] - V[o], b = V[j] - V[o];
                const double w = a.dot(b) / a.cross(b).norm() / 2;
                l.insert(l.end(), {{i, j, -w}, {j, i, -w}, {i, i, w}, {j, j, w}});
                m.push_back({i, i, area / 3});
                edge += (V[i] - V[j]).norm() / (3 * faces.size());
            }
        }
        L.setFromTriplets(l.begin(), l.end());
        M.setFromTriplets(m.begin(), m.end());
    }

    vec normal(const std::array<int, 3>& f) const { return (V[f[1]] - V[f[0]]).cross(V[f[2]] - V[f[0]]); }

    vecs gradient(const Vec& u) const {
        vecs G;
        for (const auto& f : F) {
            const vec n = normal(f);
            vec g = vec::Zero();
            for (int k = 0; k < 3; k++)
                g += u[f[k]] * n.cross(V[f[(k + 2) % 3]] - V[f[(k + 1) % 3]]);
            G.push_back(g / n.squaredNorm());
        }
        return G;
    }

    // integrated on the vertices
    Vec divergence(const vecs& X) const {
        Vec d = Vec::Zero(V.size());
        for (size_t t = 0; t < F.size(); t++) {
            const vec n = normal(F[t]);
            for (int k = 0; k < 3; k++)
                d[F[t][k]] += n.cross(V[F[t][(k + 2) % 3]] - V[F[t][(k + 1) % 3]]).dot(X[t]) / (2 * n.norm());
        }
        return d;
    }
};

// upright and centered
vecs placed(const vecs& V) {
    vec lo = vec::Constant(1e9), hi = -lo;
    vecs X;
    for (const vec& p : V) {
        X.push_back(vec(p[0], -p[2], p[1]));
        lo = lo.cwiseMin(X.back());
        hi = hi.cwiseMax(X.back());
    }
    for (vec& p : X)
        p = (p - (lo + hi) / 2) * 1.45 / (hi - lo)[2] - vec(0, 0, 0.09);
    return X;
}

vec closest(const vec& p, const vec& a, const vec& b, const vec& c) {
    const vec n = (b - a).cross(c - a), q = p - (p - a).dot(n) / n.squaredNorm() * n;
    if ((b - a).cross(q - a).dot(n) >= 0 && (c - b).cross(q - b).dot(n) >= 0 && (a - c).cross(q - c).dot(n) >= 0)
        return q;
    vec best = a;
    for (const auto& [u, v] : {std::pair{a, b}, {b, c}, {c, a}}) {
        const vec e = u + std::clamp((p - u).dot(v - u) / (v - u).squaredNorm(), 0., 1.) * (v - u);
        if ((e - p).norm() < (best - p).norm())
            best = e;
    }
    return best;
}

// follows the gradient of the distance down to its source
vecs descend(const Geometry& geo, const Vec& distance, int start) {
    const vecs G = geo.gradient(distance);
    vecs path{geo.V[start]};
    const double step = 0.01;
    for (int i = 0; i < 1000; i++) {
        const vec p = path.back();
        vec down = vec::Zero();
        std::vector<size_t> near;
        for (size_t f = 0; f < geo.F.size(); f++) {
            const double r = (geo.V[geo.F[f][0]] - p).norm();
            if (r < 0.1)
                near.push_back(f);
            if (r < 0.035)
                down -= G[f];
        }
        const vec to = p + step * down.normalized();
        vec next = vec::Constant(1e9);
        double left = 1e9;
        for (size_t f : near) {
            const auto& [a, b, c] = geo.F[f];
            const vec q = closest(to, geo.V[a], geo.V[b], geo.V[c]);
            if ((q - to).norm() < (next - to).norm()) {
                next = q;
                left = std::min({distance[a], distance[b], distance[c]});
            }
        }
        path.push_back(next);
        if (left < 0.03)
            break;
    }
    return path;
}

int main(int argc, char** argv)
{
    deck.init("front", "deck.yaml", argc, argv);

    auto file = Mesh::Add("bunny.obj");
    auto bunny = Mesh::Add(placed(file->getVertices()), file->getFaces());
    const Geometry geo(bunny->getVertices(), bunny->getFaces());
    const int n = geo.V.size(), ear = 4053;

    // heat that starts from the ear, one step after the other
    const Vec delta = Vec::Unit(n, ear);
    std::vector<Vec> heat{delta};
    const SMat step = geo.M + 0.025 * geo.L;
    const Solver diffuse(step);
    for (int i = 0; i < 30; i++) {
        heat.push_back(diffuse.solve(i ? Vec(geo.M * heat.back()) : delta));
        heat.back() /= heat.back().maxCoeff();
    }

    // the heat method
    const SMat once = geo.M + geo.edge * geo.edge * geo.L;
    vecs flow = geo.gradient(Solver(once).solve(delta));
    for (vec& x : flow)
        x = -x.normalized();
    const SMat poisson = geo.L + 1e-9 * geo.M;
    Vec distance = Solver(poisson).solve(Vec(-geo.divergence(flow)));
    distance = distance.array() - distance[ear];
    if (distance.sum() < 0)
        distance = -distance;
    const double farthest = distance.maxCoeff();

    // the farthest point that the reader sees
    int start = ear;
    const vec eye = vec(-0.25, -0.85, 0.3).normalized();
    std::vector<vec> up(n, vec::Zero());
    for (const auto& f : geo.F)
        for (int v : f)
            up[v] += geo.normal(f);
    for (int v = 0; v < n; v++)
        if (up[v].normalized().dot(eye) > 0.6 && distance[v] > distance[start])
            start = v;

    // plain polyscope quantities
    auto* temperature = bunny->pc->addVertexScalarQuantity("heat", Vec(Vec::Zero(n)));
    temperature->setColorMap("coolwarm")->setMapRange({-1, 1});
    auto* geodesic = bunny->pc->addVertexDistanceQuantity("distance", distance);
    geodesic->setColorMap("coolwarm")->setMapRange({farthest, -farthest}); // white at the ear, then blue
    geodesic->setIsolinePeriod(0.09, false);
    geodesic->setIsolineDarkness(0.6);

    // arrows at regular distances
    std::vector<vec> center;
    for (const auto& f : geo.F)
        center.push_back((geo.V[f[0]] + geo.V[f[1]] + geo.V[f[2]]) / 3);
    std::vector<double> gap(center.size(), 1e9);
    vecs spread(center.size(), vec::Zero());
    for (size_t k = 0, f = 0; k < 420; k++) {
        vec mean = vec::Zero();
        for (size_t i = 0; i < center.size(); i++) {
            const double r = (center[i] - center[f]).norm();
            gap[i] = std::min(gap[i], r);
            if (r < 0.03)
                mean += flow[i];
        }
        const vec up = geo.normal(geo.F[f]).normalized();
        spread[f] = (mean - mean.dot(up) * up).normalized();
        f = std::max_element(gap.begin(), gap.end()) - gap.begin();
    }
    auto* arrows = bunny->pc->addFaceVectorQuantity("arrows", spread, polyscope::VectorType::AMBIENT);
    arrows->setVectorRadius(0.0095, false);
    arrows->setVectorColor(glm::vec3(0.1, 0.12, 0.2));

    // the values are sent again only when they change
    bunny->updater = [=, sent = vec(-1, -1, -1), length = -1.](TimeObject t) mutable {
        // the heat fades before the distance grows
        const double d = t.duringKeyframe("distance", "path"), x = t.duringKeyframe("flow");
        const double h = std::max(0., t.duringKeyframe("heat", "distance") - 2 * d);
        const double s = std::clamp(t.secondsSinceKeyframe("heat") / 5., 0., 1.) * (heat.size() - 1.001);
        const int i = int(s);
        const vec now(h, d, h > 0 ? s : 0);
        const bool changed = now != sent;
        sent = now;
        if (d > 0.5) {
            if (changed)
                geodesic->updateData(Vec((2 * d - 1) * distance));
            geodesic->setEnabled(true);
        } else {
            if (changed)
                temperature->updateData(Vec(h * ((1 - s + i) * heat[i] + (s - i) * heat[i + 1])));
            temperature->setEnabled(true);
        }
        arrows->setEnabled(x > 0.01);
        if (x > 0.01 && x != length) {
            length = x;
            vecs A = spread;
            for (vec& a : A)
                a *= 0.095 * x;
            arrows->updateData(A);
        }
    };
    deck.registerObject("bunny", bunny);

    // the shortest path to the ear, and a ball on it
    const vecs path = descend(geo, distance, start);
    auto geodesic_line = Curve3D::Add(path, false, 0.009);
    geodesic_line->pc->setColor(glm::vec3(0.77, 0.33, 0.18));
    deck.registerObject("geodesic", geodesic_line);
    Snippet::derive("ball", std::function<vec(const TimeObject&)>([path](const TimeObject& t) {
        const double back = 0.5 - 0.5 * std::cos(0.45 * t.secondsSinceKeyframe("path"));
        const double s = back * (path.size() - 1.001);
        const vec p = path[int(s)] + (s - int(s)) * (path[int(s) + 1] - path[int(s)]);
        const double a = Snippet::get("bunny_turn").num() * M_PI / 180;
        return vec(vec(std::cos(a) * p[0] - std::sin(a) * p[1], std::sin(a) * p[0] + std::cos(a) * p[1], p[2])
                   + Snippet::get("bunny_pos").v3());
    }));

    // the panel of the two parameters of the ripples, large enough to be used in a web page
    Params::Add("h", 0.5, 0., 1.);
    Params::Add("w", 12., 0., 25.);
    Params::setVisible("h", Params::Visible::Panel);
    Params::setVisible("w", Params::Visible::Panel);
    deck.registerObject("panel", ImGuiWidgets::Add([] {
        const ImVec2 screen = ImGui::GetIO().DisplaySize;
        ImGui::SetWindowFontScale(1.6f);
        ImGui::SetWindowPos(ImVec2(0.64f * screen.x, 0.8f * screen.y));
        ImGui::SetWindowSize(ImVec2(0.24f * screen.x, 3.3f * ImGui::GetFrameHeightWithSpacing()));
        // the camera still turns outside of the panel
        ImGui::GetIO().WantCaptureMouse = ImGui::IsWindowHovered() || ImGui::IsAnyItemActive();
        // a video leaves the parameters out
        if (Options::ExportMode)
            Params::DrawVisible(false);
    }, "slide parameters"));
    deck.run();
    return 0;
}
