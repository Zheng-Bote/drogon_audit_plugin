cmake_minimum_required(VERSION 3.28)

project(drogon_audit_plugin
    VERSION 0.1.0
    DESCRIPTION "A Drogon Plugin for database-backed audit logging"
    HOMEPAGE_URL "https://github.com/Zheng-Bote/drogon_audit_plugin"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Drogon REQUIRED)
find_package(JsonCpp REQUIRED)

add_library(${PROJECT_NAME} SHARED
    src/AuditLogPlugin.cpp
)
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(${PROJECT_NAME} PUBLIC 
    Drogon::Drogon
    JsonCpp::JsonCpp
)
