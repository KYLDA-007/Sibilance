cmake_minimum_required(VERSION 3.16)

project(Sibilance VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(Sibilance
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    sheetview.h
    sheetview.cpp
    panel.h
    graphview.h
    graphview.cpp
    crossoverview.h
    crossoverview.cpp
    roomview.h
    roomview.cpp
    crossovergraph.h
    crossovergraph.cpp
    bandpassgraph.h
    bandpassgraph.cpp
)
target_link_libraries(Sibilance PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

set_target_properties(Sibilance PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Sibilance
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
