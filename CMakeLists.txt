# The Haiku client of the Exponential content REST API: libexponentialcms_client (C++17, Haiku's Network and
# Support Kits) and, with EXP_BUILD_EXAMPLE, the ExpReader example app. Builds on Haiku, or on Linux with the Haiku
# cross-compiler (cmake/haiku-cross.cmake).
cmake_minimum_required(VERSION 3.16)
file(STRINGS VERSION EXP_VERSION LIMIT_COUNT 1)
project(exponentialcms-client-haiku VERSION ${EXP_VERSION} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(EXP_BUILD_EXAMPLE "Build the ExpReader example app" ON)
# The develop directory of the Haiku the library is built for (on Haiku /boot/system/develop; when cross-compiling
# the one in the sysroot). HAIKU_LIB_DIR differs for a secondary architecture (develop/lib/x86).
set(HAIKU_DEVELOP "${CMAKE_SYSROOT}/boot/system/develop" CACHE PATH "Haiku develop directory")
set(HAIKU_LIB_DIR "${HAIKU_DEVELOP}/lib" CACHE PATH "Haiku develop/lib directory of the target architecture")

include(GNUInstallDirs)

foreach(lib netservices2 netservices shared)
  find_library(HAIKU_LIB_${lib} NAMES lib${lib}.a PATHS "${HAIKU_LIB_DIR}" NO_DEFAULT_PATH NO_CMAKE_FIND_ROOT_PATH)
  if(NOT HAIKU_LIB_${lib})
    message(FATAL_ERROR "lib${lib}.a is not in ${HAIKU_LIB_DIR} (install haiku_devel)")
  endif()
endforeach()

set(EXP_PUBLIC_HEADERS src/ExpClient.h src/ExpModels.h)
add_library(exponentialcms_client SHARED src/ExpClient.cpp src/ExpModels.cpp ${EXP_PUBLIC_HEADERS})
set_target_properties(exponentialcms_client PROPERTIES
  VERSION ${PROJECT_VERSION} SOVERSION 0 PUBLIC_HEADER "${EXP_PUBLIC_HEADERS}")
target_include_directories(exponentialcms_client
  PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src> $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/exponential>
  PRIVATE "${HAIKU_DEVELOP}/headers/private/netservices2" "${HAIKU_DEVELOP}/headers/private/shared"
          "${HAIKU_DEVELOP}/headers/private/support")
target_compile_options(exponentialcms_client PRIVATE -Wall)
# The HTTP and JSON code of the Network Kit is static (libnetservices2.a, libshared.a); the rest is the system's.
target_link_libraries(exponentialcms_client
  PRIVATE ${HAIKU_LIB_netservices2} ${HAIKU_LIB_netservices} ${HAIKU_LIB_shared}
  PUBLIC be bnetapi network)

configure_file(exponentialcms-client.pc.in exponentialcms-client.pc @ONLY)

install(TARGETS exponentialcms_client EXPORT ExponentialClientTargets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/exponential)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/exponentialcms-client.pc DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
install(EXPORT ExponentialClientTargets NAMESPACE Exponential::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ExponentialClient FILE ExponentialClientConfig.cmake)

if(EXP_BUILD_EXAMPLE)
  add_executable(ExpReader example/ExpReader.cpp)
  # Haiku loads an application like a shared object: its code is position independent (-fPIC, not -fPIE).
  target_compile_options(ExpReader PRIVATE -fPIC)
  target_link_libraries(ExpReader PRIVATE exponentialcms_client be)
  install(TARGETS ExpReader RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()
