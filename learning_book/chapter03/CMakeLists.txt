project(learning_book_chapter03)

add_executable(nonconcurrent nonconcurrent.cpp)

# Find Boost with required components
find_package(Boost REQUIRED COMPONENTS thread chrono)

add_executable(concurrent concurrent.cpp)

target_link_libraries(concurrent 
    PRIVATE 
    Boost::thread
    Boost::chrono
)

add_executable(unblocked unblocked.cpp)

add_executable(blocked blocked.cpp)

add_executable(poll poll.cpp)

add_executable(poll_work poll_work.cpp)

add_executable(remove_work remove_work.cpp)

add_executable(multi_threads multi_threads.cpp)

target_link_libraries(multi_threads 
    PRIVATE 
    Boost::thread
)


add_executable(uncalled_bind uncalled_bind.cpp)
add_executable(argument_bind argument_bind.cpp)
add_executable(signature_bind signature_bind.cpp)


# find_package(Boost REQUIRED COMPONENTS random)

# add_executable(rangen_boost_2 rangen_boost_2.cpp)
# target_link_libraries(rangen_boost_2 
#     PRIVATE 
#     Boost::random
# )
