#include <gtest/gtest.h>
#include "particules.hxx"

TEST(Vector3DTest, Addition) {
    const Vector3D a{1.0, 2.0, 3.0};
    const Vector3D b{4.0, 5.0, 6.0};

    const Vector3D resultat = a + b;

    EXPECT_DOUBLE_EQ(resultat.x, 5.0);
    EXPECT_DOUBLE_EQ(resultat.y, 7.0);
    EXPECT_DOUBLE_EQ(resultat.z, 9.0);
}

TEST(Vector3DTest, Norme) {
    const Vector3D v{3.0, 4.0, 0.0};

    EXPECT_DOUBLE_EQ(norm(v), 5.0);
}

TEST(Vector3DTest, Soustraction) {
    const Vector3D a{1.0, 2.0, 3.0};
    const Vector3D b{4.0, 5.0, 6.0};
    const Vector3D r = a - b;
    EXPECT_DOUBLE_EQ(r.x, -3.0);
    EXPECT_DOUBLE_EQ(r.y, -3.0);
    EXPECT_DOUBLE_EQ(r.z, -3.0);
}

TEST(Vector3DTest, MultiplicationScalaire) {
    const Vector3D v{1.0, -2.0, 3.0};
    const Vector3D r = -2.0 * v;
    EXPECT_DOUBLE_EQ(r.x, -2.0);
    EXPECT_DOUBLE_EQ(r.y, 4.0);
    EXPECT_DOUBLE_EQ(r.z, -6.0);
    EXPECT_DOUBLE_EQ(v.y, -2.0); // L'operande reste intact.
}

TEST(Vector3DTest, MultiplicationParZero) {
    const Vector3D r = 0.0 * Vector3D{1.0, -2.0, 3.0};
    EXPECT_DOUBLE_EQ(r.x, 0.0);
    EXPECT_DOUBLE_EQ(r.y, 0.0);
    EXPECT_DOUBLE_EQ(r.z, 0.0);
}

TEST(Vector3DTest, NormeDuVecteurNul) {
    EXPECT_DOUBLE_EQ(norm(Vector3D{0.0, 0.0, 0.0}), 0.0);
}

TEST(Vector3DTest, NormeAvecComposantesNegatives) {
    EXPECT_NEAR(norm(Vector3D{-3.0, -4.0, 0.0}), 5.0, 1e-12);
}
