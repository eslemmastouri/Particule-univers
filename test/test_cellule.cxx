#include <gtest/gtest.h>
#include "cellule.hxx"

TEST(CelluleTest, InitialementVide) {
    const Cellule c;
    EXPECT_TRUE(c.getParticules().empty());
    EXPECT_TRUE(c.getVoisines().empty());
}

TEST(CelluleTest, AjouterParticules) {
    Cellule c;
    c.ajouterParticule(3);
    c.ajouterParticule(7);
    const auto& indices = c.getParticules();
    ASSERT_EQ(indices.size(), 2u);
    EXPECT_EQ(indices[0], 3u);
    EXPECT_EQ(indices[1], 7u);
}

TEST(CelluleTest, AjouterVoisines) {
    Cellule c;
    c.ajouterVoisine(1);
    c.ajouterVoisine(5);
    const auto& voisines = c.getVoisines();
    ASSERT_EQ(voisines.size(), 2u);
    EXPECT_EQ(voisines[0], 1u);
    EXPECT_EQ(voisines[1], 5u);
}

TEST(CelluleTest, ViderParticulesConserveVoisines) {
    Cellule c;
    c.ajouterParticule(3);
    c.ajouterVoisine(5);
    c.viderParticules();
    c.viderParticules(); // Vider une cellule deja vide reste valide.
    EXPECT_TRUE(c.getParticules().empty());
    ASSERT_EQ(c.getVoisines().size(), 1u);
    EXPECT_EQ(c.getVoisines()[0], 5u);
    c.ajouterParticule(8);
    ASSERT_EQ(c.getParticules().size(), 1u);
    EXPECT_EQ(c.getParticules()[0], 8u);
}
