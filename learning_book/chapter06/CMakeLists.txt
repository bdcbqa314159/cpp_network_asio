project(learning_book_chapter06)

find_package(Boost REQUIRED COMPONENTS thread chrono)
add_executable(connectsync connectsync.cpp)

target_link_libraries(connectsync
    PRIVATE
    Boost::thread
)

add_executable(connectasync connectasync.cpp)

target_link_libraries(connectasync 
    PRIVATE 
    Boost::thread
)

add_executable(serverasync serverasync.cpp)

target_link_libraries(serverasync 
    PRIVATE 
    Boost::thread
)


add_executable(readwritesocket readwritesocket.cpp)

target_link_libraries(readwritesocket 
    PRIVATE 
    Boost::thread
)

add_executable(echoserver echoserver.cpp wrapper.cpp)

target_link_libraries(echoserver 
    PRIVATE 
    Boost::thread
)

add_executable(clienthttpget clienthttpget.cpp wrapper.cpp)

target_link_libraries(clienthttpget 
    PRIVATE 
    Boost::thread
)
