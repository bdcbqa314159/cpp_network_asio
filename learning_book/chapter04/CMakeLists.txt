project(learning_book_chapter04)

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
add_executable(class_bind class_bind.cpp)

add_executable(io_service_bind io_service_bind.cpp)

target_link_libraries(io_service_bind 
    PRIVATE 
    Boost::thread
)

add_executable(mutex_bind mutex_bind.cpp)

target_link_libraries(mutex_bind 
    PRIVATE 
    Boost::thread
)

add_executable(post post.cpp)

target_link_libraries(post 
    PRIVATE 
    Boost::thread
)

add_executable(dispatch dispatch.cpp)

target_link_libraries(dispatch 
    PRIVATE 
    Boost::thread
)
