cmake_minimum_required(VERSION 3.20)
project(ArielStealer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT WIN32)
  message(FATAL_ERROR "ArielStealer targets Windows")
endif()

include(FetchContent)
FetchContent_Declare(sqlite3_amalgamation
  URL https://www.sqlite.org/2024/sqlite-amalgamation-3450300.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_GetProperties(sqlite3_amalgamation)
if(NOT sqlite3_amalgamation_POPULATED)
  FetchContent_Populate(sqlite3_amalgamation)
endif()

add_library(sqlite3 STATIC "${sqlite3_amalgamation_SOURCE_DIR}/sqlite3.c")
target_include_directories(sqlite3 PUBLIC "${sqlite3_amalgamation_SOURCE_DIR}")

set(ARIEL_CORE
  src/payload.cpp
  src/util.cpp
  src/crypto.cpp
  src/browser.cpp
  src/discord.cpp
  src/config.cpp
  src/archive.cpp
  src/net.cpp
  src/persist.cpp
  src/screenshot.cpp
  src/injection.cpp
  src/evasion.cpp
  src/collectors.cpp
  src/antivirus.cpp
  src/script.cpp)

set(ARIEL_LIBS sqlite3 bcrypt crypt32 winhttp advapi32 shell32 ole32 windowscodecs user32 iphlpapi)

if(NOT DEFINED ARIEL_OUTPUT_NAME OR ARIEL_OUTPUT_NAME STREQUAL "")
  set(ARIEL_OUTPUT_NAME "ariel")
endif()

option(ARIEL_BUILD_DLL "Build the DLL/CPL payload variant" OFF)
option(ARIEL_BUILD_LOADER "Build the shellcode loader variants" OFF)

add_executable(ariel src/main.cpp ${ARIEL_CORE})

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/ariel.rc")
  target_sources(ariel PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/ariel.rc")
endif()

set_target_properties(ariel PROPERTIES
  OUTPUT_NAME "${ARIEL_OUTPUT_NAME}"
  WIN32_EXECUTABLE TRUE)

target_include_directories(ariel PRIVATE src)
target_compile_definitions(ariel PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(ariel PRIVATE ${ARIEL_LIBS})

if(MSVC)
  target_compile_options(ariel PRIVATE /EHa)
  target_link_options(ariel PRIVATE /MANIFEST:NO /ENTRY:wmainCRTStartup)
endif()

if(ARIEL_BUILD_LOADER)
  add_executable(ariel_loader src/loader_exe.cpp)

  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/ariel.rc")
    target_sources(ariel_loader PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/ariel.rc")
  endif()

  set_target_properties(ariel_loader PROPERTIES
    OUTPUT_NAME "${ARIEL_OUTPUT_NAME}_loader"
    WIN32_EXECUTABLE TRUE)

  target_include_directories(ariel_loader PRIVATE src)
  target_compile_definitions(ariel_loader PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)

  if(MSVC)
    target_compile_options(ariel_loader PRIVATE /EHa)
    target_link_options(ariel_loader PRIVATE /MANIFEST:NO /ENTRY:wWinMainCRTStartup)
  endif()

  add_library(ariel_loader_dll SHARED src/loader_dll.cpp)

  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/ariel.rc")
    target_sources(ariel_loader_dll PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/ariel.rc")
  endif()

  set_target_properties(ariel_loader_dll PROPERTIES
    OUTPUT_NAME "${ARIEL_OUTPUT_NAME}_loader_dll")

  target_include_directories(ariel_loader_dll PRIVATE src)
  target_compile_definitions(ariel_loader_dll PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)

  if(MSVC)
    target_compile_options(ariel_loader_dll PRIVATE /EHa)
    target_link_options(ariel_loader_dll PRIVATE /MANIFEST:NO)
  endif()
endif()

if(ARIEL_BUILD_DLL)
  add_library(ariel_dll SHARED ${ARIEL_CORE} src/dllmain.cpp)

  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/ariel.rc")
    target_sources(ariel_dll PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/ariel.rc")
  endif()

  set_target_properties(ariel_dll PROPERTIES
    OUTPUT_NAME "${ARIEL_OUTPUT_NAME}_dll")

  target_include_directories(ariel_dll PRIVATE src)
  target_compile_definitions(ariel_dll PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
  target_link_libraries(ariel_dll PRIVATE ${ARIEL_LIBS})

  if(MSVC)
    target_compile_options(ariel_dll PRIVATE /EHa)
    target_link_options(ariel_dll PRIVATE /MANIFEST:NO)
  endif()
endif()
