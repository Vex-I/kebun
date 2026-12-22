cmake_minimum_required(VERSION 3.23)
project(Kebun LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CURSES_NEED_NCURSES TRUE)
find_package(Curses REQUIRED)

add_executable(${PROJECT_NAME}
    main.cpp
    src/client.cpp
    src/l-system.cpp
    src/notify.cpp
    src/session.cpp
    src/storage.cpp
    src/theme.cpp
    src/timer.cpp
    src/tree.cpp
    src/turtle-interpreter.cpp
    src/interface/dashboard.cpp
    src/interface/focus.cpp
    src/interface/forest.cpp
    src/interface/widgets.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CURSES_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${CURSES_LIBRARIES})
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME kebun)

include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES README.md docs/Usage.md DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/doc/kebun)
