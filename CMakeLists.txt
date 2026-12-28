cmake_minimum_required(VERSION 3.14)

project(dsrpc VERSION 1.0.0 LANGUAGES CXX)

add_library(dsrpc STATIC
    src/rpc.cpp
)
add_library(dsrpc::dsrpc ALIAS dsrpc)

target_compile_features(dsrpc PUBLIC cxx_std_17)

include(GNUInstallDirs)

target_include_directories(dsrpc
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(WIN32)
    target_link_libraries(dsrpc PRIVATE kernel32)
endif()

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    option(DSRPC_INSTALL "Enable install targets for dsrpc" ON)
else()
    option(DSRPC_INSTALL "Enable install targets for dsrpc" OFF)
endif()

if(DSRPC_INSTALL)
    include(CMakePackageConfigHelpers)

    install(
        TARGETS dsrpc
        EXPORT dsrpcTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )

    install(
        DIRECTORY include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )

    install(
        EXPORT dsrpcTargets
        FILE dsrpcTargets.cmake
        NAMESPACE dsrpc::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/dsrpc
    )

    configure_package_config_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/cmake/dsrpcConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/dsrpcConfig.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/dsrpc
    )

    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/dsrpcConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
    )

    install(
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/dsrpcConfig.cmake
            ${CMAKE_CURRENT_BINARY_DIR}/dsrpcConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/dsrpc
    )
endif()
