cmake_minimum_required(VERSION 3.26)

project(WebEditor VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Автоматическая обработка Qt-файлов (MOC, UI, RCC)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Поиск библиотек Qt 5
find_package(Qt5 COMPONENTS Widgets WebEngineWidgets REQUIRED)

# Указываем список исходных файлов вручную для контроля
set(SOURCES
    "src/main.cpp"
    "src/mainwewindow.cpp"
    "inc/mainwewindow.h"
)

# WIN32 скрывает консольное окно в Windows
add_executable(WebEditor WIN32 ${SOURCES})

# Подключаем папку inc, чтобы CMake видел "mainwewindow.h"
target_include_directories(WebEditor PRIVATE "${CMAKE_SOURCE_DIR}/inc")

# Линковка библиотек
target_link_libraries(WebEditor PRIVATE
    Qt5::Widgets
    Qt5::WebEngineWidgets
)
