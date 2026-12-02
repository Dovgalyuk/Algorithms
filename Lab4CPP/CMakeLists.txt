add_executable(Lab4CPP
        kruskal.h
        kruskal.cpp
        helper.h
        helper.cpp
        main.cpp
)

target_include_directories(Lab4CPP PUBLIC ../LibraryCPPTemplate)

#add_subdirectory(Tests)