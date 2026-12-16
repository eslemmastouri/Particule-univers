#include <gtest/gtest.h>
#include "univers.hxx"
#include <algorithm>
#include <cmath>
#include <vector>

namespace {
double energieGravitation(const std::vector<Particule>& ps) {
    double e = 0.0;
    for (const auto& p : ps) {
        const auto v = p.getSpeed();
        e += 0.5*p.getMasse()*(v.x*v.x + v.y*v.y + v.z*v.z);
    }
    for (std::size_t i = 0; i < ps.size(); ++i)
        for (std::size_t j = i+1; j < ps.size(); ++j)
            e -= ps[i].getMasse()*ps[j].getMasse() /
                 norm(ps[j].getPosition()-ps[i].getPosition());
    return e;
}
}

TEST(VerletGravitationTest, ParticuleLibre) {
    std::vector<Particule> ps = {Particule(2.0, 0, 0, {2, 3, 4}, {1, -2, 0.5}, {0, 0, 0})};
    calculerForces(ps);
    verletStep(ps, 0.1);
    EXPECT_NEAR(ps[0].getPosition().x, 2.1, 1e-12);
    EXPECT_NEAR(ps[0].getPosition().y, 2.8, 1e-12);
    EXPECT_NEAR(ps[0].getPosition().z, 4.05, 1e-12);
    EXPECT_DOUBLE_EQ(ps[0].getSpeed().x, 1.0);
    EXPECT_DOUBLE_EQ(ps[0].getSpeed().y, -2.0);
    EXPECT_DOUBLE_EQ(ps[0].getSpeed().z, 0.5);
}

TEST(VerletGravitationTest, UnPasDeuxCorpsAvecSolutionCalculee) {
    std::vector<Particule> ps = {
        Particule(1, 0, 0, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}),
        Particule(1, 1, 0, {1, 0, 0}, {0, 0, 0}, {0, 0, 0})
    };
    calculerForces(ps);
    verletStep(ps, 0.1);
    EXPECT_NEAR(ps[0].getPosition().x, 0.005, 1e-12);
    EXPECT_NEAR(ps[1].getPosition().x, 0.995, 1e-12);
    const double nouvelleForce = 1.0/(0.99*0.99);
    const double vitesse = 0.05*(1.0 + nouvelleForce);
    EXPECT_NEAR(ps[0].getForce().x, nouvelleForce, 1e-12);
    EXPECT_NEAR(ps[0].getSpeed().x, vitesse, 1e-12);
    EXPECT_NEAR(ps[1].getSpeed().x, -vitesse, 1e-12);
}

TEST(VerletGravitationTest, EnergieResteProcheSurUneOrbiteCourte) {
    const double v = std::sqrt(0.5);
    std::vector<Particule> ps = {
        Particule(1, 0, 0, {-0.5, 0, 0}, {0, -v, 0}, {0, 0, 0}),
        Particule(1, 1, 0, {0.5, 0, 0}, {0, v, 0}, {0, 0, 0})
    };
    calculerForces(ps);
    const double e0 = energieGravitation(ps);
    double erreurMax = 0.0;
    for (int i = 0; i < 1000; ++i) {
        verletStep(ps, 0.001);
        const double e = energieGravitation(ps);
        ASSERT_TRUE(std::isfinite(e)) << "Pas : " << i;
        erreurMax = std::max(erreurMax, std::abs(e-e0)/std::abs(e0));
    }
    EXPECT_LT(erreurMax, 1e-6);
}

TEST(VerletLennardJonesTest, ParticuleLibre) {
    Univers u(2, {
        Particule(2.0, 0, 0, {2, 3, 0}, {1, -2, 0}, {0, 0, 0})
    }, {10, 10}, 2.5);
    u.evoluer(0.1);
    const auto& p = u.getParticules()[0];
    EXPECT_NEAR(p.getPosition().x, 2.1, 1e-12);
    EXPECT_NEAR(p.getPosition().y, 2.8, 1e-12);
    EXPECT_DOUBLE_EQ(p.getSpeed().x, 1.0);
    EXPECT_DOUBLE_EQ(p.getSpeed().y, -2.0);
}

TEST(VerletLennardJonesTest, ChangementDeCelluleSansDoublon) {
    Univers u(2, {
        Particule(1, 0, 0, {2.49, 1, 0}, {1, 0, 0}, {0, 0, 0})
    }, {10, 10}, 2.5);
    ASSERT_EQ(u.getCellules().size(), 16u);
    ASSERT_EQ(u.getCellules()[0].getParticules().size(), 1u);
    u.evoluer(0.02);
    EXPECT_NEAR(u.getParticules()[0].getPosition().x, 2.51, 1e-12);
    EXPECT_TRUE(u.getCellules()[0].getParticules().empty());
    ASSERT_EQ(u.getCellules()[1].getParticules().size(), 1u);
    EXPECT_EQ(u.getCellules()[1].getParticules()[0], 0u);
    std::size_t total = 0;
    for (const auto& c : u.getCellules()) total += c.getParticules().size();
    EXPECT_EQ(total, 1u);
}

TEST(VerletLennardJonesTest, NouvelleInteractionApresChangementDeCellule) {
    const double dt = 1e-4;
    Univers u(2, {
        Particule(1, 0, 0, {2.49999, 1, 0}, {1, 0, 0}, {0, 0, 0}),
        Particule(1, 1, 0, {5.00004, 1, 0}, {0, 0, 0}, {0, 0, 0})
    }, {10, 10}, 2.5);
    ASSERT_EQ(u.getParticules().size(), 2u);
    ASSERT_DOUBLE_EQ(norm(u.getParticules()[0].getForce()), 0.0);
    u.evoluer(dt);
    const auto& ps = u.getParticules();
    const double r = ps[1].getPosition().x - ps[0].getPosition().x;
    ASSERT_LT(r, 2.5);
    const double force = 24.0/r *
        (std::pow(1.0/r, 6) - 2.0*std::pow(1.0/r, 12));
    EXPECT_GT(ps[0].getForce().x, 0.0);
    EXPECT_NEAR(ps[0].getForce().x, force, 1e-12);
    EXPECT_NEAR(ps[1].getForce().x, -force, 1e-12);
    EXPECT_NEAR(ps[0].getSpeed().x, 1.0 + 0.5*dt*force, 1e-12);
    EXPECT_NEAR(ps[1].getSpeed().x, -0.5*dt*force, 1e-12);
}
