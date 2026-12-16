#include <gtest/gtest.h>
#include "univers.hxx"
#include <algorithm>
#include <stdexcept>
#include <vector>

TEST(UniversTest, ConstructionEnUneDeuxEtTroisDimensions) {
    for (int dim = 1; dim <= 3; ++dim) {
        SCOPED_TRACE(dim);
        Univers u(dim, {}, std::vector<double>(dim, 10.0), 2.5);
        EXPECT_EQ(u.getDimension(), dim);
        EXPECT_EQ(u.getNbrParticules(), 0);
        std::size_t total = 1;
        for (int d = 0; d < dim; ++d) {
            EXPECT_EQ(u.getNombreCellules(d), 4);
            total *= 4;
        }
        EXPECT_EQ(u.getCellules().size(), total);
    }
}

TEST(UniversTest, DimensionsInvalides) {
    EXPECT_THROW(Univers(0, {}, {}, 2.5), std::invalid_argument);
    EXPECT_THROW(Univers(4, {}, {10, 10, 10, 10}, 2.5), std::invalid_argument);
}

TEST(UniversTest, NombreDeLongueursIncompatible) {
    EXPECT_THROW(Univers(2, {}, {10}, 2.5), std::invalid_argument);
    EXPECT_THROW(Univers(2, {}, {10, 10, 10}, 2.5), std::invalid_argument);
}

TEST(UniversTest, LongueursInvalides) {
    EXPECT_THROW(Univers(2, {}, {10, 0}, 2.5), std::invalid_argument);
    EXPECT_THROW(Univers(2, {}, {-1, 10}, 2.5), std::invalid_argument);
}

TEST(UniversTest, RayonsDeCoupureInvalides) {
    EXPECT_THROW(Univers(2, {}, {10, 10}, 0.0), std::invalid_argument);
    EXPECT_THROW(Univers(2, {}, {10, 10}, -1.0), std::invalid_argument);
}

TEST(UniversTest, IndiceDeDimensionInvalide) {
    Univers u(2, {}, {10, 10}, 2.5);
    EXPECT_THROW(u.getNombreCellules(-1), std::out_of_range);
    EXPECT_THROW(u.getNombreCellules(2), std::out_of_range);
    EXPECT_THROW(u.setDimension(0), std::invalid_argument);
    EXPECT_THROW(u.setDimension(4), std::invalid_argument);
    EXPECT_EQ(u.getDimension(), 2);
}

TEST(UniversTest, CellulesCouvrentUneLongueurNonMultipleDeLaCoupure) {
    const Particule p(1, 0, 0, {7.2, 5.8, 0}, {0, 0, 0}, {0, 0, 0});
    Univers u(2, {p}, {7.3, 5.9}, 2.5);
    EXPECT_EQ(u.getNombreCellules(0), 2);
    EXPECT_EQ(u.getNombreCellules(1), 2);
    ASSERT_EQ(u.getCellules().size(), 4u);
    ASSERT_EQ(u.getCellules()[3].getParticules().size(), 1u);
    EXPECT_EQ(u.getCellules()[3].getParticules()[0], 0u);
}

TEST(UniversTest, VoisinagesEnDeuxDimensions) {
    Univers u(2, {}, {10, 10}, 2.5);
    const auto& cellules = u.getCellules();
    ASSERT_EQ(cellules.size(), 16u);
    const auto& coin = cellules[0].getVoisines();
    const auto& centre = cellules[5].getVoisines(); // Coordonnees (1,1).
    EXPECT_EQ(coin.size(), 4u);   // Inclut la cellule elle-meme.
    EXPECT_EQ(centre.size(), 9u);
    EXPECT_NE(std::find(centre.begin(), centre.end(), 5u), centre.end());
    auto copie = centre;
    std::sort(copie.begin(), copie.end());
    EXPECT_EQ(std::unique(copie.begin(), copie.end()), copie.end());
}

TEST(UniversTest, ChaqueParticuleEstAffecteeUneSeuleFois) {
    const std::vector<Particule> ps = {
        Particule(1, 40, 0, {8, 8, 0}, {0, 0, 0}, {0, 0, 0}),
        Particule(1, 10, 0, {1, 1, 0}, {0, 0, 0}, {0, 0, 0}),
        Particule(1, 30, 0, {4, 4, 0}, {0, 0, 0}, {0, 0, 0})
    };
    Univers u(2, ps, {10, 10}, 2.5);
    ASSERT_EQ(u.getParticules().size(), ps.size());
    EXPECT_EQ(u.getNbrParticules(), 3);
    std::vector<int> occurrences(ps.size(), 0);
    for (const auto& cellule : u.getCellules()) {
        for (const auto indice : cellule.getParticules()) {
            ASSERT_LT(indice, occurrences.size());
            ++occurrences[indice];
        }
    }
    for (std::size_t i = 0; i < occurrences.size(); ++i)
        EXPECT_EQ(occurrences[i], 1) << "Indice de particule : " << i;
}

TEST(UniversTest, RemplacerParticulesActualiseCellulesEtForces) {
    Univers u(2, {
        Particule(1, 0, 0, {1, 1, 0}, {0, 0, 0}, {0, 0, 0}),
        Particule(1, 1, 0, {4, 4, 0}, {0, 0, 0}, {0, 0, 0})
    }, {10, 10}, 2.5);
    u.setParticules({
        Particule(1, 42, 1, {8, 8, 0}, {0, 0, 0}, {99, 99, 99})
    });
    ASSERT_EQ(u.getParticules().size(), 1u);
    EXPECT_EQ(u.getParticules()[0].getId(), 42);
    EXPECT_TRUE(u.getCellules()[0].getParticules().empty());
    EXPECT_TRUE(u.getCellules()[5].getParticules().empty());
    ASSERT_EQ(u.getCellules()[15].getParticules().size(), 1u);
    EXPECT_EQ(u.getCellules()[15].getParticules()[0], 0u);
    EXPECT_DOUBLE_EQ(norm(u.getParticules()[0].getForce()), 0.0);
}
