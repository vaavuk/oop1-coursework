
cmake_minimum_required(VERSION 3.22)

project(Disabled_wheel VERSION 0.1 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(GNUInstallDirs)

# ==============================================================================
# Qt 6
# ==============================================================================
find_package(Qt6 6.10 REQUIRED COMPONENTS
    Quick
    QuickControls2
)

qt_standard_project_setup(REQUIRES 6.10)

# ==============================================================================
# Box2D v2.4.1
# ==============================================================================
include(FetchContent)

set(BOX2D_BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(BOX2D_BUILD_TESTBED OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    box2d
    GIT_REPOSITORY https://github.com/erincatto/box2d.git
    GIT_TAG v2.4.1
)

FetchContent_MakeAvailable(box2d)

# ==============================================================================
# Imported content
# ==============================================================================
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(importedcontent)
endif()

# ==============================================================================
# Автоматическое подключение спрайтов
# ==============================================================================
file(GLOB ZOMBIE_SPRITES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/images/sprites/zombie_animated/*.png"
)

set(ZOMBIE_SPRITE_FILES "")

foreach(SPRITE IN LISTS ZOMBIE_SPRITES)

    get_filename_component(SPRITE_NAME "${SPRITE}" NAME)

    set_source_files_properties("${SPRITE}" PROPERTIES
        QT_RESOURCE_ALIAS "images/sprites/zombie_animated/${SPRITE_NAME}"
    )

    list(APPEND ZOMBIE_SPRITE_FILES "${SPRITE}")

endforeach()

# ==============================================================================
# Executable
# ==============================================================================
qt_add_executable(appDisabled_wheel
    main.cpp
)

# ==============================================================================
# QML Module
# ==============================================================================
qt_add_qml_module(appDisabled_wheel
    URI Disabled_wheel
    VERSION 1.0

    QML_FILES
        Main.qml
        MenuView.qml
        SplashScreen.qml
        GameView.qml

    SOURCES
        GameWorld.h
        zombie.h
        zombie.cpp

    RESOURCES
        images/sprites/wheelchair.png

        audio/effects/splash.wav

        images/logo_fa.png
        images/main_menu_bg.png
        images/aboba.png
        images/start_button.png
        images/exit_button.png
        images/logo.png

        ${ZOMBIE_SPRITE_FILES}
)

# ==============================================================================
# Target properties
# ==============================================================================
set_target_properties(appDisabled_wheel PROPERTIES
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING
        ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    WIN32_EXECUTABLE TRUE
)

# ==============================================================================
# Linking
# ==============================================================================
target_link_libraries(appDisabled_wheel
    PRIVATE
        Qt6::Quick
        Qt6::QuickControls2
        box2d
)

# ==============================================================================
# Installation
# ==============================================================================
install(TARGETS appDisabled_wheel
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
