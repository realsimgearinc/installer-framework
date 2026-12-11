qt_add_executable(binarycreator binarycreator/main.cpp)
target_include_directories(binarycreator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/binarycreator
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(binarycreator PRIVATE installer)

qt_add_executable(repogen repogen/repogen.cpp)
target_include_directories(repogen PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/repogen
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(repogen PRIVATE installer)

install(TARGETS binarycreator repogen RUNTIME DESTINATION bin)
