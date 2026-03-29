cmake_minimum_required(VERSION 3.16)
project(TrieWordsearchGUI)

set(CMAKE_CXX_STANDARD 17)

# Adjust to your FLTK build location
set(FLTK_DIR "C:/fltk/build")

find_package(FLTK REQUIRED NO_MODULE)

include_directories(
    ${FLTK_INCLUDE_DIR}
    C:/fltk
)

add_executable(TrieWordsearchGUI
    main.cpp
    Trie.cpp
    Node.cpp
)

target_link_libraries(TrieWordsearchGUI
    fltk
)
