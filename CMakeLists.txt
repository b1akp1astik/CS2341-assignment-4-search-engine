cmake_minimum_required(VERSION 3.15)
project(FinalProjExamples)

# filesystem.h require C++17
set(CMAKE_CXX_STANDARD 17)

file(COPY sample_data/ DESTINATION sample_data/)

# show compiler output and enable warnings
set(CMAKE_VERBOSE_MAKEFILE ON)
add_compile_options(-Wall -Wextra -pedantic)

add_executable(rapidJSONExample rapidJSONExample.cpp)
add_executable(supersearch main.cpp tree/avl_tree.h catch2/catch_tests.cpp catch2/catch_tests.h search_engine/SuperSearch.cpp search_engine/SuperSearch.h database/index_handler.cpp database/index_handler.h database/document_parser.cpp database/document_parser.h search_engine/query_processor.cpp search_engine/query_processor.h utils/utils.cpp utils/utils.h)


# this makes sure we also link rapidjson
target_include_directories(rapidJSONExample PRIVATE rapidjson/)


add_library(porter2-stemmer ../utils/porter2_stemmer/porter2_stemmer.cpp)
target_include_directories(porter2-stemmer PUBLIC ${PROJECT_SOURCE_DIR})
target_compile_options(porter2-stemmer PUBLIC ${STDOPT})


target_link_libraries(supersearch porter2-stemmer)

include(CTest)
add_executable(tests_avl tree/avl_tests.cpp)
add_test(NAME TestAVL COMMAND tests_avl)
add_executable(tests_index database/database_tests.cpp database/index_handler.cpp database/document_parser.cpp utils/utils.cpp)
add_test(NAME TestIndex COMMAND tests_index)
target_link_libraries(tests_index porter2-stemmer)

set(CMAKE_VERBOSE_MAKEFILE OFF)
