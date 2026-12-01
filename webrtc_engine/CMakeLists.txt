add_library(xrtc_engine SHARED xrtc_engine.cpp)
set_target_properties(xrtc_engine PROPERTIES
    AUTOMOC OFF
    AUTOUIC OFF
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
    WINDOWS_EXPORT_ALL_SYMBOLS OFF
)
if(APPLE)
    set_target_properties(xrtc_engine PROPERTIES INSTALL_NAME_DIR "@rpath")
endif()

set(public_include_dir "${CMAKE_CURRENT_BINARY_DIR}/include")
configure_file(ixrtc_engine.h "${public_include_dir}/ixrtc_engine.h" COPYONLY)
include(GenerateExportHeader)
generate_export_header(xrtc_engine
    EXPORT_FILE_NAME "${public_include_dir}/xrtc_engine_export.h"
)
target_include_directories(xrtc_engine PUBLIC "${public_include_dir}")

install(FILES
    "${public_include_dir}/ixrtc_engine.h"
    "${public_include_dir}/xrtc_engine_export.h"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)
