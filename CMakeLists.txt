cmake_minimum_required(VERSION 3.10)
project(CompilerProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(compiler
    main.cpp
    lexer.cpp
    parser.cpp
    semantic.cpp
    tac.cpp
    optimizer.cpp
)

# If you have any additional libraries, add them here
# target_link_libraries(compiler some_lib)