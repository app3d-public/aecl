cmake_minimum_required(VERSION 3.17)

if(NOT DEFINED ACBT_PROJECT_LOADED)
    include(cmake/project.cmake)
endif()

project(aecl
    VERSION 0.0.1
    LANGUAGES CXX C
    DESCRIPTION "App3d Extended Content Loader")

if(NOT DEFINED ACBT_LOADED)
    include(cmake/utils.cmake)
endif()

create_symbol_export_file()

add_files(${PROJECT_NAME} RECURSE "${CMAKE_CURRENT_SOURCE_DIR}/src")

if (NOT TARGET acul)
    add_subdirectory(modules/acul)
endif()
if (NOT TARGET umbf)
    add_subdirectory(modules/umbf)
endif()

add_library(${PROJECT_NAME} SHARED ${AECL_SRC})
set_target_properties(${PROJECT_NAME} PROPERTIES
    DEFINE_SYMBOL AECL_BUILD
    CXX_VISIBILITY_PRESET hidden
)
target_include_directories(${PROJECT_NAME} PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/modules/3rd-party/"
    "${CMAKE_CURRENT_SOURCE_DIR}/modules/3rd-party/earcut/include/"
    "${AECL_CONFIGURE_PATH}"
)

function(aecl_add_libheif)
    set(ENABLE_PLUGIN_LOADING OFF)
    set(WITH_X264 OFF)
    set(WITH_X265 OFF)
    set(WITH_FFMPEG_DECODER OFF)
    set(WITH_LIBDE265 ON)
    set(WITH_AOM_DECODER ON)
    set(WITH_AOM_ENCODER ON)
    set(WITH_EXAMPLES OFF)
    set(BUILD_TESTING OFF)
    add_subdirectory(modules/3rd-party/libheif)
endfunction()

function(aecl_add_openimageio)
    if(NOT DEFINED CMAKE_DEBUG_POSTFIX)
        set(CMAKE_DEBUG_POSTFIX "" CACHE STRING "Library naming postfix for Debug builds")
    endif()
    if(MINGW)
        get_filename_component(toolchain_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
        get_filename_component(toolchain_prefix "${toolchain_bin}" DIRECTORY)
        list(APPEND CMAKE_PREFIX_PATH "${toolchain_prefix}")
    endif()
    set(USE_FFmpeg OFF)
    set(USE_OpenVDB OFF)
    set(USE_OpenCV OFF)
    set(USE_DCMTK OFF)
    set(USE_Ptex OFF)
    set(USE_LibRaw OFF)
    set(USE_Freetype OFF)
    set(USE_PYTHON OFF)
    set(USE_QT OFF)
    set(OIIO_BUILD_TESTS OFF)
    set(BUILD_TESTING OFF)
    set(BUILD_DOCS OFF)
    set(ROBINMAP_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/modules/3rd-party/robin-map/include")
    set(OIIO_BUILD_TOOLS OFF)
    set(STOP_ON_WARNING OFF)
    aecl_add_libheif()
    set(Libheif_FOUND TRUE)
    get_target_property(Libheif_VERSION heif VERSION)
    set(LIBHEIF_LIBRARIES heif)
    install(TARGETS heif EXPORT OIIO_EXPORTED_TARGETS
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib)
    add_subdirectory(modules/3rd-party/OpenImageIO)
    foreach(oiio_target IN ITEMS OpenImageIO OpenImageIO_Util)
        target_include_directories(${oiio_target} BEFORE PUBLIC
            "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/modules/3rd-party/OpenImageIO/src/include>"
            "$<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/include>"
        )
        get_target_property(oiio_headers ${oiio_target} INTERFACE_INCLUDE_DIRECTORIES)
        set_property(TARGET ${oiio_target} APPEND PROPERTY
            INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${oiio_headers}")
    endforeach()
endfunction()
aecl_add_openimageio()

target_link_libraries(${PROJECT_NAME} PRIVATE
    acul
    umbf
)
target_link_libraries(${PROJECT_NAME} PUBLIC OpenImageIO)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(WIN32)
    gen_manifest_lib(lib${PROJECT_NAME} ${PROJECT_VERSION})
endif()

set_target_properties(${PROJECT_NAME}
    PROPERTIES
    CXX_EXTENSIONS YES
)
