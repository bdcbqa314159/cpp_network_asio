project(learning_book_chapter03)

add_executable(stl stl.cpp)
add_executable(lexical lexical.cpp)

add_executable(rangen_boost_1 rangen_boost_1.cpp)

find_package(Boost REQUIRED COMPONENTS random)

add_executable(rangen_boost_2 rangen_boost_2.cpp)
target_link_libraries(rangen_boost_2 
    PRIVATE 
    Boost::random
)
