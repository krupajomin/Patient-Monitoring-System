cmake_minimum_required(VERSION 3.16)

project(PatientMonitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt5 REQUIRED COMPONENTS
    Core
    Widgets
)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

include_directories(./include)

add_executable(PatientMonitor
    main.cpp
    src/mainwindow.cpp
    src/DataSimulator.cpp
    src/ecgwidget.cpp
    src/widgets/vitalcard.cpp
    include/mainwindow.h
    include/DataSimulator.h
    include/ecgwidget.h
    include/VitalSigns.h
    include/widgets/vitalcard.h
)

target_link_libraries(PatientMonitor PRIVATE
    Qt5::Core
    Qt5::Widgets
)
