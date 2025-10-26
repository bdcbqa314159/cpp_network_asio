project(learning_book_chapter06)

find_package(Boost REQUIRED COMPONENTS thread chrono)
add_executable(connectsync connectsync.cpp)

target_link_libraries(connectsync
    PRIVATE
    Boost::thread
)

# add_executable(strand strand.cpp)

# target_link_libraries(strand 
#     PRIVATE 
#     Boost::thread
# )

# add_executable(strand_wrap strand_wrap.cpp)

# target_link_libraries(strand_wrap 
#     PRIVATE 
#     Boost::thread
# )

# add_executable(exception exception.cpp)

# target_link_libraries(exception 
#     PRIVATE 
#     Boost::thread
# )

# add_executable(exception_2 exception_2.cpp)

# target_link_libraries(exception_2 
#     PRIVATE 
#     Boost::thread
# )

# add_executable(errorcode errorcode.cpp)

# target_link_libraries(errorcode 
#     PRIVATE 
#     Boost::thread
# )

# add_executable(errorcode_2 errorcode_2.cpp)

# target_link_libraries(errorcode_2 
#     PRIVATE 
#     Boost::thread
# )

# add_executable(timer timer.cpp)

# target_link_libraries(timer 
#     PRIVATE 
#     Boost::thread
# )

# add_executable(timer_2 timer_2.cpp)

# target_link_libraries(timer_2 
#     PRIVATE 
#     Boost::thread
# )

# add_executable(timer_3 timer_3.cpp)

# target_link_libraries(timer_3 
#     PRIVATE 
#     Boost::thread
# )

