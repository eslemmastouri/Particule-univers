find_package(Doxygen QUIET)

if(DOXYGEN_FOUND)
    add_custom_target(doc
        COMMAND Doxygen::doxygen
                "${CMAKE_CURRENT_SOURCE_DIR}/doxyfilerc"
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        COMMENT "Generation de la documentation HTML"
        VERBATIM
    )
else()
    message(STATUS "Doxygen absent : cible doc indisponible.")
endif()