cmake_minimum_required(VERSION 3.10)
project(BankingSystem VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

file(GLOB_RECURSE SRC_FILES src/*.cpp)
list(FILTER SRC_FILES EXCLUDE REGEX "src/main\\.cpp$")

file(GLOB_RECURSE MAIN_FILE src/main.cpp)

add_executable(BankingSystem ${SRC_FILES} ${MAIN_FILE})

target_compile_options(BankingSystem PRIVATE -Wall -Wextra -Wpedantic)

# Build test executables: exclude main.cpp to avoid duplicate main() definition
file(GLOB_RECURSE TEST_FILES tests/*.cpp)
if(TEST_FILES)
	add_executable(test_auth ${SRC_FILES} ${TEST_FILES})
	target_compile_options(test_auth PRIVATE -Wall -Wextra -Wpedantic)
endif()
