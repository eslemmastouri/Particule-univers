#include <gtest/gtest.h>
#include "univers.hxx"

#include <stdexcept>

namespace {
    Particule creerParticule(Vector3D position, Vector3D vitesse) {
        return Particule(1.0,0,0,position,vitesse,{0.0, 0.0, 0.0});
    }
} // namespace

TEST(ConditionsLimitesTest, ReflexionSurLeBordSuperieur) {
    Univers univers(2,{creerParticule({9.5, 4.0, 0.0}, {2.0, 1.0, 0.0})},{10.0, 10.0},2.5);

    univers.evoluer(0.5);

    ASSERT_EQ(univers.getNbrParticules(), 1);
    const Particule& particule = univers.getParticules()[0];

    EXPECT_NEAR(particule.getPosition().x, 9.5, 1e-12);
    EXPECT_NEAR(particule.getPosition().y, 4.5, 1e-12);
    EXPECT_NEAR(particule.getSpeed().x, -2.0, 1e-12);
    EXPECT_NEAR(particule.getSpeed().y, 1.0, 1e-12);
}

TEST(ConditionsLimitesTest, ReflexionSurLeBordInferieur) {
    Univers univers(1,{creerParticule({0.5, 0.0, 0.0}, {-2.0, 0.0, 0.0})},{10.0},2.5);

    univers.evoluer(0.5);

    ASSERT_EQ(univers.getNbrParticules(), 1);
    const Particule& particule = univers.getParticules()[0];

    EXPECT_NEAR(particule.getPosition().x, 0.5, 1e-12);
    EXPECT_NEAR(particule.getSpeed().x, 2.0, 1e-12);
}

TEST(ConditionsLimitesTest, AbsorptionSupprimeLaParticule) {
    Univers univers(1,{creerParticule({9.5, 0.0, 0.0}, {2.0, 0.0, 0.0})},{10.0},2.5);

    univers.setConditionsLimites(
        0,
        ConditionLimite::Absorption,
        ConditionLimite::Absorption
    );

    univers.evoluer(0.5);

    EXPECT_EQ(univers.getNbrParticules(), 0);
    EXPECT_TRUE(univers.getParticules().empty());
}

TEST(ConditionsLimitesTest, PeriodiqueTransporteSansModifierLaVitesse) {
    Univers univers(1,{creerParticule({9.5, 0.0, 0.0}, {2.0, 0.0, 0.0})},{10.0},2.5);

    univers.setConditionsLimites(0,ConditionLimite::Periodique,ConditionLimite::Periodique);

    univers.evoluer(0.5);

    ASSERT_EQ(univers.getNbrParticules(), 1);
    const Particule& particule = univers.getParticules()[0];

    EXPECT_NEAR(particule.getPosition().x, 0.5, 1e-12);
    EXPECT_NEAR(particule.getSpeed().x, 2.0, 1e-12);
}

TEST(ConditionsLimitesTest, ConditionsDifferentesSurLesDeuxBords) {
    Univers univers(1,{creerParticule({9.5, 0.0, 0.0}, {2.0, 0.0, 0.0})},{10.0},2.5);

    univers.setConditionsLimites(0,ConditionLimite::Absorption,ConditionLimite::Reflexion);

    univers.evoluer(0.5);

    ASSERT_EQ(univers.getNbrParticules(), 1);
    EXPECT_NEAR(univers.getParticules()[0].getPosition().x, 9.5, 1e-12);
    EXPECT_NEAR(univers.getParticules()[0].getSpeed().x, -2.0, 1e-12);
}

TEST(ConditionsLimitesTest, RefuseUnAxeInvalide) {
    Univers univers(2, {}, {10.0, 10.0}, 2.5);

    EXPECT_THROW(
        univers.setConditionsLimites(
            -1,
            ConditionLimite::Reflexion,
            ConditionLimite::Reflexion
        ),
        std::out_of_range
    );

    EXPECT_THROW(
        univers.setConditionsLimites(
            2,
            ConditionLimite::Reflexion,
            ConditionLimite::Reflexion
        ),
        std::out_of_range
    );
}

TEST(ConditionsLimitesTest, RefuseUnePeriodiciteSurUnSeulBord) {
    Univers univers(1, {}, {10.0}, 2.5);

    EXPECT_THROW(
        univers.setConditionsLimites(
            0,
            ConditionLimite::Periodique,
            ConditionLimite::Reflexion
        ),
        std::invalid_argument
    );
}
