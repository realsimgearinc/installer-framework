cmake_minimum_required(VERSION 3.21)

project(QtInstallerFramework VERSION 4.11.0 LANGUAGES C CXX)

set(IFW_REQUIRED_QT_VERSION 6.11.1)
set(IFW_REPOSITORY_FORMAT_VERSION 1.0.0)
set(IFW_CACHE_FORMAT_VERSION 1.2.0)
set(IFW_GIT_SHA1 "" CACHE STRING "Source revision that installerbase reports")

if(APPLE)
    enable_language(OBJCXX)
    message(WARNING "The macOS configuration of this build is not tested.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(Qt6 ${IFW_REQUIRED_QT_VERSION} EXACT REQUIRED COMPONENTS
    Core
    CorePrivate
    Gui
    Widgets
    Network
    Xml
    Concurrent
    Qml
    QmlPrivate
    UiTools
    Core5Compat
)
if(NOT Qt6_VERSION VERSION_EQUAL IFW_REQUIRED_QT_VERSION)
    message(FATAL_ERROR "Qt ${IFW_REQUIRED_QT_VERSION} is necessary. Found Qt ${Qt6_VERSION}.")
endif()
string(REPLACE "." ";" ifw_required_qt_version_parts ${IFW_REQUIRED_QT_VERSION})
list(GET ifw_required_qt_version_parts 0 IFW_REQUIRED_QT_VERSION_MAJOR)
list(GET ifw_required_qt_version_parts 1 IFW_REQUIRED_QT_VERSION_MINOR)
list(GET ifw_required_qt_version_parts 2 IFW_REQUIRED_QT_VERSION_PATCH)

find_package(ZLIB REQUIRED)
find_package(BZip2 REQUIRED)
find_package(LibLZMA REQUIRED)
if(APPLE)
    find_package(Iconv REQUIRED)
endif()

if(NOT IFW_GIT_SHA1 AND EXISTS ${PROJECT_SOURCE_DIR}/.git)
    find_package(Git QUIET)
    if(Git_FOUND)
        execute_process(
            COMMAND ${GIT_EXECUTABLE} rev-list --abbrev-commit -n1 HEAD
            WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
            OUTPUT_VARIABLE IFW_GIT_SHA1
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )
    endif()
endif()

string(LENGTH ${PROJECT_VERSION_MINOR} ifw_version_minor_length)
string(LENGTH ${PROJECT_VERSION_PATCH} ifw_version_patch_length)
if(ifw_version_minor_length GREATER 2 OR ifw_version_patch_length GREATER 2)
    message(FATAL_ERROR "IFW_VERSION has two digits for each version part.")
endif()
string(REGEX REPLACE "^(.)$" "0\\1" ifw_version_major ${PROJECT_VERSION_MAJOR})
string(REGEX REPLACE "^(.)$" "0\\1" ifw_version_minor ${PROJECT_VERSION_MINOR})
string(REGEX REPLACE "^(.)$" "0\\1" ifw_version_patch ${PROJECT_VERSION_PATCH})

add_library(ifw_config INTERFACE)
target_compile_definitions(ifw_config INTERFACE
    NOMINMAX
    QT_NO_CAST_FROM_ASCII
    QT_STRICT_ITERATORS
    QT_USE_QSTRINGBUILDER
    IFW_DISABLE_TRANSLATIONS
    _GIT_SHA1_=${IFW_GIT_SHA1}
    IFW_VERSION_STR=${PROJECT_VERSION}
    IFW_VERSION=0x${ifw_version_major}${ifw_version_minor}${ifw_version_patch}
    IFW_REPOSITORY_FORMAT_VERSION=${IFW_REPOSITORY_FORMAT_VERSION}
    IFW_CACHE_FORMAT_VERSION=${IFW_CACHE_FORMAT_VERSION}
)
if(WIN32)
    target_link_libraries(ifw_config INTERFACE user32)
    if(MSVC)
        target_link_options(ifw_config INTERFACE /DEPENDENTLOADFLAG:0x800)
    endif()
elseif(APPLE)
    target_compile_options(ifw_config INTERFACE -fvisibility=hidden -fvisibility-inlines-hidden)
    target_link_libraries(ifw_config INTERFACE "-framework Carbon" "-framework Security")
else()
    target_link_libraries(ifw_config INTERFACE util)
endif()

add_subdirectory(src/libs/3rdparty/libarchive)
add_subdirectory(src/libs/installer)
add_subdirectory(src/sdk)
add_subdirectory(tools)
