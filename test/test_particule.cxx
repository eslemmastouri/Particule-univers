#include <gtest/gtest.h>
#include "particules.hxx"

TEST(ParticuleTest, ConstructeurEtAccesseurs) {
    const Particule p(2.5, 7, 1, {1, 2, 3}, {4, 5, 6}, {7, 8, 9});
    EXPECT_DOUBLE_EQ(p.getMasse(), 2.5);
    EXPECT_EQ(p.getId(), 7);
    EXPECT_EQ(p.getCategory(), 1);
    EXPECT_DOUBLE_EQ(p.getPosition().x, 1.0);
    EXPECT_DOUBLE_EQ(p.getPosition().y, 2.0);
    EXPECT_DOUBLE_EQ(p.getPosition().z, 3.0);
    EXPECT_DOUBLE_EQ(p.getSpeed().x, 4.0);
    EXPECT_DOUBLE_EQ(p.getSpeed().y, 5.0);
    EXPECT_DOUBLE_EQ(p.getSpeed().z, 6.0);
    EXPECT_DOUBLE_EQ(p.getForce().x, 7.0);
    EXPECT_DOUBLE_EQ(p.getForce().y, 8.0);
    EXPECT_DOUBLE_EQ(p.getForce().z, 9.0);
}

TEST(ParticuleTest, ModifierPositionConserveLesAutresAttributs) {
    Particule p(2.5, 7, 1, {1, 2, 3}, {4, 5, 6}, {7, 8, 9});
    p.setPosition({10, 11, 12});
    EXPECT_DOUBLE_EQ(p.getPosition().x, 10.0);
    EXPECT_DOUBLE_EQ(p.getPosition().y, 11.0);
    EXPECT_DOUBLE_EQ(p.getPosition().z, 12.0);
    EXPECT_DOUBLE_EQ(p.getMasse(), 2.5);
    EXPECT_EQ(p.getId(), 7);
    EXPECT_EQ(p.getCategory(), 1);
    EXPECT_DOUBLE_EQ(p.getSpeed().x, 4.0);
    EXPECT_DOUBLE_EQ(p.getSpeed().y, 5.0);
    EXPECT_DOUBLE_EQ(p.getSpeed().z, 6.0);
    EXPECT_DOUBLE_EQ(p.getForce().x, 7.0);
    EXPECT_DOUBLE_EQ(p.getForce().y, 8.0);
    EXPECT_DOUBLE_EQ(p.getForce().z, 9.0);
}

TEST(ParticuleTest, ModifierVitesseEtForce) {
    Particule p(1.0, 0, 0, {1, 2, 3}, {0, 0, 0}, {0, 0, 0});
    p.setSpeed({-1, 2, -3});
    p.setForce({4, -5, 6});
    EXPECT_DOUBLE_EQ(p.getSpeed().x, -1.0);
    EXPECT_DOUBLE_EQ(p.getSpeed().y, 2.0);
    EXPECT_DOUBLE_EQ(p.getSpeed().z, -3.0);
    EXPECT_DOUBLE_EQ(p.getForce().x, 4.0);
    EXPECT_DOUBLE_EQ(p.getForce().y, -5.0);
    EXPECT_DOUBLE_EQ(p.getForce().z, 6.0);
    EXPECT_DOUBLE_EQ(p.getPosition().x, 1.0);
    EXPECT_DOUBLE_EQ(p.getPosition().y, 2.0);
    EXPECT_DOUBLE_EQ(p.getPosition().z, 3.0);
}

TEST(ParticuleTest, ModifierMasseIdentifiantCategorie) {
    Particule p(1.0, 0, 0, {1, 2, 3}, {0, 0, 0}, {0, 0, 0});
    p.setMasse(3.5);
    p.setId(42);
    p.setCategory(2);
    EXPECT_DOUBLE_EQ(p.getMasse(), 3.5);
    EXPECT_EQ(p.getId(), 42);
    EXPECT_EQ(p.getCategory(), 2);
    EXPECT_DOUBLE_EQ(p.getPosition().x, 1.0);
    EXPECT_DOUBLE_EQ(p.getPosition().y, 2.0);
    EXPECT_DOUBLE_EQ(p.getPosition().z, 3.0);
}
