file(GLOB_RECURSE MOON_SOURCES CONFIGURE_DEPENDS *.cpp *.cc *.c)
file(GLOB_RECURSE MOON_HEADERS CONFIGURE_DEPENDS *.h *.hpp)

add_library(moon STATIC ${MOON_SOURCES} ${MOON_HEADERS})
redefine_file_macro("${MOON_SOURCES}")

target_compile_features(moon PUBLIC cxx_std_20)

target_include_directories(moon
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(moon PUBLIC moon_options)

target_link_libraries(moon PUBLIC Threads::Threads)

if(WIN32)
    target_link_libraries(moon PRIVATE dbghelp)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_libraries(moon PRIVATE PkgConfig::MOON_LIBDW)
    target_link_libraries(moon PRIVATE ${CMAKE_DL_LIBS})
endif()

target_link_libraries(moon PUBLIC yaml-cpp::yaml-cpp)

target_link_libraries(moon PUBLIC Boost::context)

add_dependencies(moon moon_third_party_dependencies)

target_compile_options(moon PRIVATE
    $<$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>:
        -Werror
    >
)

install(TARGETS moon
    EXPORT moonTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(TARGETS moon_options EXPORT moonTargets)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

find_package(OpenSSL REQUIRED)
target_link_libraries(moon PUBLIC OpenSSL::SSL OpenSSL::Crypto)