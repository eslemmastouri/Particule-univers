include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)



add_executable(tests_particules
    test_vecteur.cxx
    test_particule.cxx
    test_cellule.cxx
    test_univers.cxx
    test_forces.cxx
    test_verlet.cxx
    test_conditions_limites.cxx
)

target_link_libraries(tests_particules PRIVATE
    simulation
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests_particules)