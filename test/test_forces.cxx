#include <gtest/gtest.h>
#include "univers.hxx"
#include <algorithm>
#include <cmath>
#include <vector>
#include <limits>

namespace {
Particule creerParticule(int id, Vector3D x, double masse = 1.0) {
    return Particule(masse, id, 0, x, {0, 0, 0}, {0, 0, 0});
}

// Reference quadratique, sans grille et avec la meme coupure.
// Le coefficient est calcule via U'(r)/r avec des puissances explicites.
std::vector<Vector3D> referenceLJ(const std::vector<Particule>& ps,
                                double epsilon, double sigma, double rCut) {
    std::vector<Vector3D> forces(ps.size(), {0, 0, 0});
    for (std::size_t i = 0; i < ps.size(); ++i) {
        for (std::size_t j = i + 1; j < ps.size(); ++j) {
            const auto a = ps[i].getPosition();
            const auto b = ps[j].getPosition();
            const double dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
            const double r = std::sqrt(dx*dx + dy*dy + dz*dz);
            if (r > rCut) continue;
            const double derivee = 24.0 * epsilon / r *
                (std::pow(sigma/r, 6) - 2.0*std::pow(sigma/r, 12));
            const double coef = derivee/r;
            forces[i].x += coef*dx; forces[j].x -= coef*dx;
            forces[i].y += coef*dy; forces[j].y -= coef*dy;
            forces[i].z += coef*dz; forces[j].z -= coef*dz;
        }
    }
    return forces;
}
}

TEST(GravitationTest, DeuxMassesAvecSolutionAnalytique) {
    std::vector<Particule> ps = {
        creerParticule(0, {0, 0, 0}, 2.0),
        creerParticule(1, {2, 0, 0}, 3.0)
    };
    calculerForces(ps);
    EXPECT_NEAR(ps[0].getForce().x, 1.5, 1e-12);
    EXPECT_NEAR(ps[1].getForce().x, -1.5, 1e-12);
    EXPECT_DOUBLE_EQ(ps[0].getForce().y, 0.0);
    EXPECT_DOUBLE_EQ(ps[0].getForce().z, 0.0);
    EXPECT_NEAR(norm(ps[0].getForce() + ps[1].getForce()), 0.0, 1e-12);
}

TEST(GravitationTest, DeuxCalculsSuccessifsNeCumulentPasLesForces) {
    std::vector<Particule> ps = {
        creerParticule(0, {0, 0, 0}), creerParticule(1, {1, 0, 0})
    };
    calculerForces(ps);
    calculerForces(ps);
    EXPECT_NEAR(ps[0].getForce().x, 1.0, 1e-12);
    EXPECT_NEAR(ps[1].getForce().x, -1.0, 1e-12);
}

TEST(LennardJonesTest, RepulsionADistanceSigma) {
    Univers u(2, {creerParticule(0, {1, 1, 0}),
                  creerParticule(1, {2, 1, 0})}, {10, 10}, 2.5);
    EXPECT_NEAR(u.getParticules()[0].getForce().x, -24.0, 1e-12);
    EXPECT_NEAR(u.getParticules()[1].getForce().x, 24.0, 1e-12);
    EXPECT_NEAR(norm(u.getParticules()[0].getForce() +
                     u.getParticules()[1].getForce()), 0.0, 1e-12);
}

TEST(LennardJonesTest, ForceNulleAuMinimumDuPotentiel) {
    const double r = std::pow(2.0, 1.0/6.0);
    Univers u(2, {creerParticule(0, {1, 1, 0}),
                  creerParticule(1, {1+r, 1, 0})}, {10, 10}, 2.5);
    EXPECT_NEAR(norm(u.getParticules()[0].getForce()), 0.0, 1e-12);
    EXPECT_NEAR(norm(u.getParticules()[1].getForce()), 0.0, 1e-12);
}

TEST(LennardJonesTest, AttractionAuDelaDuMinimum) {
    const double r = 1.5;
    const double attendu = 24.0/r *
        (std::pow(1.0/r, 6) - 2.0*std::pow(1.0/r, 12));
    Univers u(2, {creerParticule(0, {1, 1, 0}),
                  creerParticule(1, {1+r, 1, 0})}, {10, 10}, 2.5);
    EXPECT_GT(u.getParticules()[0].getForce().x, 0.0);
    EXPECT_NEAR(u.getParticules()[0].getForce().x, attendu, 1e-12);
    EXPECT_NEAR(u.getParticules()[1].getForce().x, -attendu, 1e-12);
}

TEST(LennardJonesTest, AucuneForceAuDelaDeLaCoupure) {
    Univers u(2, {creerParticule(0, {1, 1, 0}),
                  creerParticule(1, {3.6, 1, 0})}, {10, 10}, 2.5);
    EXPECT_DOUBLE_EQ(norm(u.getParticules()[0].getForce()), 0.0);
    EXPECT_DOUBLE_EQ(norm(u.getParticules()[1].getForce()), 0.0);
}

TEST(LennardJonesTest, PrendEnCompteEpsilonEtSigma) {
    const double epsilon = 2.0, sigma = 0.75;
    Univers u(2, {creerParticule(0, {1, 1, 0}, 2.0),
                  creerParticule(1, {1+sigma, 1, 0}, 3.0)},
              {10, 10}, 2.5*sigma, epsilon, sigma);
    // La loi LJ utilise epsilon et sigma, sans facteur de masses.
    EXPECT_NEAR(u.getParticules()[0].getForce().x,
                -24.0*epsilon/sigma, 1e-10);
}

TEST(LennardJonesTest, CellulesCorrespondentAUneReferenceToutesPaires) {
    for (int dim = 1; dim <= 3; ++dim) {
        SCOPED_TRACE(dim);
        std::vector<Particule> ps;
        int id = 0;
        for (int k = 0; k < (dim == 3 ? 5 : 1); ++k)
            for (int j = 0; j < (dim >= 2 ? 5 : 1); ++j)
                for (int i = 0; i < 5; ++i)
                    ps.push_back(creerParticule(id++,
                        {0.45 + 1.85*i,
                         dim >= 2 ? 0.45 + 1.85*j : 0.0,
                         dim == 3 ? 0.45 + 1.85*k : 0.0}));
        // L'ordre des indices differe de l'ordre spatial des cellules.
        std::reverse(ps.begin(), ps.end());
        std::vector<double> longueurs{10.3, 9.1, 12.3};
        longueurs.resize(dim);
        const double epsilon = 2.0, sigma = 0.9, coupure = 2.5;
        const auto attendu = referenceLJ(ps, epsilon, sigma, coupure);
        Univers u(dim, ps, longueurs, coupure, epsilon, sigma);
        ASSERT_EQ(u.getParticules().size(), attendu.size());
        for (std::size_t i = 0; i < attendu.size(); ++i) {
            SCOPED_TRACE(i);
            const auto obtenu = u.getParticules()[i].getForce();
            EXPECT_NEAR(obtenu.x, attendu[i].x, 1e-10);
            EXPECT_NEAR(obtenu.y, attendu[i].y, 1e-10);
            EXPECT_NEAR(obtenu.z, attendu[i].z, 1e-10);
        }
    }
}

TEST(LennardJonesTest, RecalculNeCumulePasLesForces) {
    Univers u(2, {creerParticule(0, {1, 1, 0}),
                  creerParticule(1, {2, 1, 0})}, {10, 10}, 2.5);
    u.forcesInteraction();
    u.forcesInteraction();
    EXPECT_NEAR(u.getParticules()[0].getForce().x, -24.0, 1e-12);
    EXPECT_NEAR(u.getParticules()[1].getForce().x, 24.0, 1e-12);
}



TEST(GraviteTest, ForceVerticaleProportionnelleALaMasse) {
    Univers univers(2,{creerParticule(0, {2.0, 5.0, 0.0}, 2.0),creerParticule(1, {8.0, 5.0, 0.0}, 3.0)},{10.0, 10.0},2.5);

    univers.setGravite(-12.0);

    const auto& particules = univers.getParticules();
    ASSERT_EQ(particules.size(), 2u);

    EXPECT_DOUBLE_EQ(particules[0].getForce().x, 0.0);
    EXPECT_DOUBLE_EQ(particules[0].getForce().y, -24.0);
    EXPECT_DOUBLE_EQ(particules[0].getForce().z, 0.0);

    EXPECT_DOUBLE_EQ(particules[1].getForce().x, 0.0);
    EXPECT_DOUBLE_EQ(particules[1].getForce().y, -36.0);
    EXPECT_DOUBLE_EQ(particules[1].getForce().z, 0.0);
}

TEST(GraviteTest, VerletCorrespondAAccelerationConstante) {
    Particule particule(2.0,0,0,{5.0, 5.0, 0.0},{1.0, 2.0, 0.0},{0.0, 0.0, 0.0});

    Univers univers(2,{particule},{10.0, 10.0},2.5);

    univers.setGravite(-12.0);
    univers.evoluer(0.1);

    const Particule& resultat =
        univers.getParticules()[0];

    // x(t) = x0 + vx*t
    EXPECT_NEAR(resultat.getPosition().x,5.1,1e-12);

    // y(t) = y0 + vy*t + 0.5*G*t²
    EXPECT_NEAR(resultat.getPosition().y,5.14,1e-12);

    EXPECT_NEAR(resultat.getSpeed().x,1.0,1e-12);

    // vy(t) = vy0 + G*t
    EXPECT_NEAR(resultat.getSpeed().y,0.8,1e-12);

    EXPECT_NEAR(resultat.getForce().y,-24.0,1e-12);
}

TEST(GraviteTest, GraviteNulleConserveLeComportementInitial) {
    Univers univers(2,{creerParticule(0,{5.0, 5.0, 0.0},2.0)},{10.0, 10.0},2.5);

    const Particule& particule = univers.getParticules()[0];

    EXPECT_DOUBLE_EQ(norm(particule.getForce()),0.0);
}

