#include "slope.h"
#include "polyscope/surface_mesh.h"
#include <Eigen/Sparse>
using namespace slope;
using SMat = Eigen::SparseMatrix<double>;
using Solver = Eigen::SimplicialLDLT<SMat>;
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

