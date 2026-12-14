add_executable(particules main.cxx)

target_link_libraries(particules PRIVATE simulation)

target_include_directories(particules PRIVATE
    "${PROJECT_SOURCE_DIR}/third_party/sciplot"
)

add_executable(courbes courbes.cxx)

target_include_directories(courbes PRIVATE
    "${PROJECT_SOURCE_DIR}/third_party/sciplot"
)

add_executable(comparaison_reflexion comparaison_reflexion.cxx)
target_link_libraries(comparaison_reflexion PRIVATE simulation)


add_executable(bassine bassine.cxx)
target_link_libraries(bassine PRIVATE simulation)