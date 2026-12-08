cmake_minimum_required(VERSION 3.20)
project(library_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_path(POSTGRESQL_INCLUDE_DIR libpq-fe.h)
find_library(POSTGRESQL_LIBRARY pq)
if(NOT POSTGRESQL_INCLUDE_DIR OR NOT POSTGRESQL_LIBRARY)
    message(FATAL_ERROR "PostgreSQL (libpq) не найден. Установите libpq-dev / postgresql-devel.")
endif()

add_executable(library_app
    src/main.cpp
    src/repository/author_repo.cpp
    src/repository/book_repo.cpp
    src/service/library_service.cpp
    src/cli/menu.cpp
)

target_include_directories(library_app PRIVATE ${POSTGRESQL_INCLUDE_DIR} src)
target_link_libraries(library_app PRIVATE ${POSTGRESQL_LIBRARY})
