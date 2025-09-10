cmake_minimum_required(VERSION 3.14...3.27)

project(milestone_1_doubly_linked_list_Ananya200517 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(milestone_1_doubly_linked_list_Ananya200517)

file(GLOB SRC *.cpp)
target_sources(milestone_1_doubly_linked_list_Ananya200517 PRIVATE ${SRC})

target_include_directories(milestone_1_doubly_linked_list_Ananya200517
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
add_custom_command(TARGET milestone_1_doubly_linked_list_Ananya200517 PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/*.json
        $<TARGET_FILE_DIR:milestone_1_doubly_linked_list_Ananya200517>
)


