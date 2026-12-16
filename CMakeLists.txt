cmake_minimum_required(VERSION 3.16)

project(pr1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(pr1 main.cpp patient.h patient.cpp doctor.h doctor.cpp person.h person.cpp vector.h)

include(GNUInstallDirs)
install(TARGETS pr1
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
