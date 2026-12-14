add_library(simulation
    particules.cxx
    univers.cxx
    cellule.cxx
    sauvegarde_vtk.cxx
)

target_include_directories(simulation PUBLIC
    "${PROJECT_SOURCE_DIR}/include"
)