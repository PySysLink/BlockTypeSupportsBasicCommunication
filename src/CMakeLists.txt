# Define the shared library
add_library(BlockTypeSupportsBasicCommunicationSupport SHARED 
            RegisterBlockFactories.cpp
            LoggerInstance.cpp
            OPCUAServerChannel.cpp)



include(FetchContent)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)


find_package(spdlog REQUIRED)
find_package(yaml-cpp REQUIRED)

add_library(yaml-cpp-static STATIC IMPORTED)

set_target_properties(yaml-cpp-static PROPERTIES
    IMPORTED_LOCATION "/usr/lib64/libyaml-cpp.a"
    INTERFACE_INCLUDE_DIRECTORIES "/usr/include"
)

find_package(fmt REQUIRED)


find_package(Eigen3 REQUIRED NO_MODULE)


find_package(PkgConfig)
pkg_check_modules(OPEN62541 REQUIRED open62541)

find_path(
    OPEN62541_INCLUDE_DIR
    NAMES open62541/server.h
    PATHS /usr/local/include /usr/include
    REQUIRED
)

find_library(
    OPEN62541_STATIC_LIBRARY
    NAMES open62541
    PATHS /usr/local/lib64 /usr/local/lib /usr/lib64 /usr/lib
    REQUIRED
)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

target_include_directories(BlockTypeSupportsBasicCommunicationSupport PRIVATE ${OPEN62541_INCLUDE_DIR})

target_link_libraries(BlockTypeSupportsBasicCommunicationSupport
    PRIVATE
        PySysLinkBase::PySysLinkBase
        yaml-cpp-static
        spdlog::spdlog_header_only
        fmt::fmt
        Eigen3::Eigen
        nlohmann_json::nlohmann_json
        ${OPEN62541_STATIC_LIBRARY}
)

# -------------------------------------------------------------------
# Filesystem
# -------------------------------------------------------------------

# only if GCC version is 8 or lower, we need to link with stdc++fs for filesystem support

IF (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    EXECUTE_PROCESS(
        COMMAND ${CMAKE_CXX_COMPILER} -dumpversion
        OUTPUT_VARIABLE GCC_VERSION
    )
    if (GCC_VERSION VERSION_LESS 9)
        target_link_libraries(BlockTypeSupportsBasicCommunicationSupport PRIVATE stdc++fs)
    endif()
endif()

# Include directories for header files
target_include_directories(BlockTypeSupportsBasicCommunicationSupport PUBLIC ${PySysLinkBase_INCLUDE_DIRS})


set_target_properties(BlockTypeSupportsBasicCommunicationSupport PROPERTIES 
    POSITION_INDEPENDENT_CODE ON
    VERSION ${PROJECT_VERSION}
    IMPORTED_LOCATION "${CMAKE_INSTALL_PREFIX}${INSTALLED_DYNAMIC_LIB_NAME}.so"
    OUTPUT_NAME "${INSTALLED_DYNAMIC_LIB_NAME}"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

target_include_directories(BlockTypeSupportsBasicCommunicationSupport
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>  # Include path for the build tree
        $<INSTALL_INTERFACE:include>                   # Include path for the installed tree
)


target_link_options(BlockTypeSupportsBasicCommunicationSupport PRIVATE
    -static-libstdc++
    -static-libgcc
)
