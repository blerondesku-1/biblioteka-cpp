cmake_minimum_required(VERSION 3.14)
project(Biblioteka LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4 /utf-8)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Çdo modul i ri në src/ përfshihet automatikisht, prandaj anëtarët
# nuk kanë nevojë ta ndryshojnë këtë skedar në branch-et e tyre.
file(GLOB BURIMET CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM BURIMET ${CMAKE_SOURCE_DIR}/src/main.cpp)

add_library(biblioteka_lib STATIC ${BURIMET})
target_include_directories(biblioteka_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(biblioteka src/main.cpp)
target_link_libraries(biblioteka PRIVATE biblioteka_lib)

enable_testing()
file(GLOB TESTET CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/test_*.cpp)
foreach(skedari ${TESTET})
  get_filename_component(emri ${skedari} NAME_WE)
  add_executable(${emri} ${skedari})
  target_link_libraries(${emri} PRIVATE biblioteka_lib)
  add_test(NAME ${emri} COMMAND ${emri})
endforeach()
