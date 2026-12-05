set ( NLOHMANN_VERSION "3.12.0" )
set ( SFML_VERSION "3.1.0" )
set ( TGUI_VERSION "1.x" )
set ( DGM_LIB_VERSION "main" )
set ( RANGEV3_VERSION "master" )
set ( FMTLIB_VERSION "12.1.0" )

CPMAddPackage("gh:nlohmann/json#v${NLOHMANN_VERSION}")

if ( "${CMAKE_SYSTEM_NAME}" STREQUAL "Android" )
	set ( BUILD_SHARED_LIBS ON )
endif()

if ( DGM_CORE_FETCH_SFML )
    set ( SFML_STATIC_LIBRARIES ${USE_SFML_TGUI_STATIC_LINKAGE} )
    set ( SFML_USE_SYSTEM_DEPS OFF )
    set ( SFML_USE_SYSTEM_DEPS_DEFAULT OFF )

    CPMAddPackage("gh:SFML/SFML#${SFML_VERSION}")
endif ()

if ( DGM_CORE_FETCH_TGUI )
    set ( TGUI_BACKEND SFML_GRAPHICS )
    set ( TGUI_STATIC_LIBRARIES ${USE_SFML_TGUI_STATIC_LINKAGE} )
    CPMAddPackage("gh:texus/TGUI#${TGUI_VERSION}")
endif ()

if ( DGM_CORE_FETCH_DGM )
    CPMAddPackage("gh:nerudaj/dgm-lib#${DGM_LIB_VERSION}")
endif ()

if ( "${CMAKE_SYSTEM_NAME}" STREQUAL "Android" )
    CPMAddPackage("gh:fmtlib/fmt#${FMTLIB_VERSION}")
    
    CPMAddPackage(
        NAME range-v3
        GITHUB_REPOSITORY ericniebler/range-v3
        GIT_TAG ${RANGEV3_VERSION}
        GIT_SUBMODULES "test"
    )
endif ()
