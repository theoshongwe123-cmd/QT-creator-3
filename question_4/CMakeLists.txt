cmake_minimum_required(VERSION 3.19)
project(question_4 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(Qt6 REQUIRED COMPONENTS Xml)

qt_standard_project_setup()

qt_add_executable(question_4
    WIN32 MACOSX_BUNDLE
    main.cpp
    widget.cpp
    widget.h
    newprocess.h newprocess.cpp
    student.h student.cpp
    studentlist.h studentlist.cpp
    xmlreader.h xmlreader.cpp
    xmlwritter.h xmlwritter.cpp
)

target_link_libraries(question_4
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Xml
)

add_subdirectory(
    ${CMAKE_CURRENT_SOURCE_DIR}/../question_1
    ${CMAKE_CURRENT_BINARY_DIR}/GetStudent
)

find_program(WINDEPLOYQT_EXECUTABLE
    NAMES windeployqt.exe
    HINTS
        "${Qt6_DIR}/../../../bin"
)

if(NOT WINDEPLOYQT_EXECUTABLE)
    message(FATAL_ERROR "windeployqt.exe could not be found")
endif()

message(STATUS "Found windeployqt: ${WINDEPLOYQT_EXECUTABLE}")


add_custom_command(TARGET question_4 POST_BUILD

    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:GetStudent>
        "$<TARGET_FILE_DIR:question_4>/GetStudent.exe"

    COMMAND "${WINDEPLOYQT_EXECUTABLE}"
        --compiler-runtime
        "$<TARGET_FILE_DIR:question_4>/GetStudent.exe"
)

include(GNUInstallDirs)

install(TARGETS question_4
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET question_4
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
