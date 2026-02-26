cmake_minimum_required(VERSION 3.16)

project(ArchaeologicalArtifactsInventory)
set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

include_directories(
    domain
    repository
    controller
    controller/commands
    controller/filters
    ui
)

file(GLOB SOURCES
    main.cpp
    domain/*.cpp
    repository/*.cpp
    controller/*.cpp
    controller/commands/*.cpp
    controller/filters/*.cpp
    ui/*.cpp
)

file(GLOB HEADERS
    domain/*.h
    repository/*.h
    controller/*.h
    controller/commands/*.h
    controller/filters/*.h
    ui/*.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})
target_link_libraries(${PROJECT_NAME} Qt6::Widgets)


add_executable(ArtifactTests
    ${CMAKE_SOURCE_DIR}/tests/test.cpp
    ${CMAKE_SOURCE_DIR}/domain/Artifact.cpp
    ${CMAKE_SOURCE_DIR}/repository/CSVRepository.cpp
    ${CMAKE_SOURCE_DIR}/controller/ArtifactController.cpp
    ${CMAKE_SOURCE_DIR}/controller/commands/AddCommand.cpp
    ${CMAKE_SOURCE_DIR}/controller/commands/DeleteCommand.cpp
    ${CMAKE_SOURCE_DIR}/controller/commands/UpdateCommand.cpp
)
target_link_libraries(ArtifactTests Qt6::Core)
