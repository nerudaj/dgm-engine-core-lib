cmake_minimum_required ( VERSION 3.31 )

project ( dgm-engine-core-lib )

option ( DGM_CORE_BOOTSTRAP_CPM "Whether to automatically download CPM" OFF )
option ( DGM_CORE_FETCH_SFML "Whether to automatically fetch SFML or just assume it exists" ON )
option ( DGM_CORE_FETCH_TGUI "Whether to automatically fetch TGUI or just assume it exists" ON )
option ( DGM_CORE_FETCH_DGM  "Whether to automatically fetch dgm-lib or just assume it exists" ON )

include ( cmake/cpp-init.cmake )

if ( DGM_CORE_BOOTSTRAP_CPM AND NOT COMMAND CPMAddPackage )
    bootstrap_cpm()
endif()

include ( cmake/dependencies.cmake )

add_subdirectory ( lib )
