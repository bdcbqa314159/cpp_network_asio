project(learning_book_chapter01)

add_executable(rangen rangen.cpp)

add_executable(pwdGen pwdGen.cpp pwdFun.cpp)
include_directories(pwdGen PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(hash hash.cpp)
