# For more information about using CMake with Android Studio, read the
# documentation: https://d.android.com/studio/projects/add-native-code.html

# Sets the minimum version of CMake required to build the native library.

cmake_minimum_required(VERSION 3.18.1)

project(Intro)
# Creates and names a library, sets it as either STATIC
# or SHARED, and provides the relative paths to its source code.
# You can define multiple libraries, and CMake builds them for you.
# Gradle automatically packages shared libraries with your APK.


set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/jniLibs/${ANDROID_ABI})


option(VRV_DYNAMIC_CAST         "Enable <dynamic_cast>"                        OFF)
option(NO_DARMS_SUPPORT         "Disable DARMS support"                        OFF)
option(NO_PAE_SUPPORT           "Disable Plaine & Easie support"               OFF)
option(NO_ABC_SUPPORT           "Disable ABC support"                          OFF)
option(NO_MUSICXML_SUPPORT      "Disable MusicXML support"                     OFF)
option(NO_MXL_SUPPORT           "Disable compressed MusicXML support"          OFF)
option(NO_HUMDRUM_SUPPORT       "Disable Humdrum support"                      ON)
option(MUSICXML_DEFAULT_HUMDRUM "Enable MusicXML to Humdrum by default"        ON)
option(NO_RUNTIME               "Disable runtime clock support"                ON)
option(BUILD_AS_LIBRARY         "Build Verovio as library"                     OFF)
option(BUILD_AS_ANDROID_LIBRARY "Build Verovio as library for Android"         ON)
option(USE_PAE_OLD_PARSER       "Use old PAE parser"                           OFF)



include_directories(inc)
#add_library(libfmod SHARED IMPORTED)
#add_library(libfmodL SHARED IMPORTED)

set(LIB_DIR ../../../)
#对应so目录，注意要先 add_library，再 set_target_properties）
#set_target_properties(libfmod PROPERTIES IMPORTED_LOCATION ${PROJECT_SOURCE_DIR}/libs/${ANDROID_ABI}/libfmod.so)
#set_target_properties(libfmodL PROPERTIES IMPORTED_LOCATION ${PROJECT_SOURCE_DIR}/libs/${ANDROID_ABI}/libfmodL.so)

set(SRC_DIR ../)

include_directories(
        include
        include/crc
        include/midi
        include/hum
        include/json
        include/pugi
        include/zip
        include/vrv
        libmei/dist
        libmei/addons
        libmei/addons
)

if(NO_DARMS_SUPPORT)
    add_definitions(-DNO_DARMS_SUPPORT)
endif()

if(NO_PAE_SUPPORT)
    add_definitions(-DNO_PAE_SUPPORT)
endif()

if(NO_HUMDRUM_SUPPORT)
    add_definitions(-DNO_HUMDRUM_SUPPORT)
else()
    file(GLOB hum_SRC "src/hum/*.cpp")
    if (MUSICXML_DEFAULT_HUMDRUM)
        add_definitions(-DMUSICXML_DEFAULT_HUMDRUM)
    endif()
endif()



# Use GLOB_RECURSE to find all source files in the directories
file(GLOB_RECURSE verovio_SRC "src/*.cpp")         # Will find src/vrv/toolkit.cpp etc.
file(GLOB_RECURSE libmei_dist_SRC "libmei/dist/*.cpp")
file(GLOB_RECURSE libmei_addons_SRC "libmei/addons/*.cpp")
# These don't have subdirectories, so GLOB is fine, but GLOB_RECURSE is safer
file(GLOB_RECURSE midi_SRC "src/midi/*.cpp")
file(GLOB_RECURSE crc_SRC "src/crc/*.cpp")

set(all_SRC
        ${verovio_SRC}
        ${libmei_dist_SRC}
        ${libmei_addons_SRC}
        ${hum_SRC}
        ${crc_SRC}
        ${midi_SRC}
        #${libfmodL}
        #${libfmod}
        src/json/jsonxx.cc
        src/pugi/pugixml.cpp
        klgverovio-lib.cpp
)
#include_directories(${MEI_DIR})
#include_directories(${HUM_DIR})
#include_directories(${JSON_DIR})
#include_directories(${MIDI_DIR})
#include_directories(${PUGI_DIR})
#include_directories(${UTF8_DIR})
add_definitions(-Wall -W -pedantic -Wno-unused-parameter -Wno-dollar-in-identifier-extension)
add_definitions(-g)
#add_definitions(-std=c++17)


#file(GLOB_RECURSE mei_src "${SRC_DIR}/libmei/*.cpp")
#file(GLOB_RECURSE cpp_src "${SRC_DIR}/src/*.cpp")#指定当前目录下的所有.cpp文件（包括子目录）
#file(GLOB_RECURSE src_src "${SRC_DIR}/*.cpp")
add_library( # Sets the name of the library.
        klgverovio-lib

        # Sets the library as a shared library.
        SHARED

        # Provides a relative path to your source file(s).
        ${all_SRC})

# Searches for a specified prebuilt library and stores the path as a
# variable. Because CMake includes system libraries in the search path by
# default, you only need to specify the name of the public NDK library
# you want to add. CMake verifies that the library exists before
# completing its build.

find_library( # Sets the name of the path variable.
        log-lib

        # Specifies the name of the NDK library that
        # you want CMake to locate.
        log )

# Specifies libraries CMake should link to your target library. You
# can link multiple libraries, such as libraries you define in this
# build script, prebuilt third-party libraries, or system libraries.


target_link_libraries( # Specifies the target library.
        klgverovio-lib
        #libfmod
        #libfmodL
        # Links the target library to the log library
        # included in the NDK.
        ${log-lib} )

