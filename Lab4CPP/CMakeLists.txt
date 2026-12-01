add_executable(Lab4CPP
        kruskal.h
        kruskal.cpp
        main.cpp
)

target_include_directories(Lab4CPP PUBLIC ../LibraryCPPTemplate)
target_link_libraries(Lab4CPP LibraryCPPTemplate)

add_subdirectory(Tests)