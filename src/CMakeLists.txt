list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

set(MC_DIST_DIR ${CMAKE_BINARY_DIR}/dist)

file(MAKE_DIRECTORY ${MC_DIST_DIR})

list(APPEND MC_SOURCE_FILES
	main.cpp
	gui/window.cpp
	gui/renderer.cpp
	gui/vao.cpp
	gui/vbo.cpp
)

add_executable(${PROJECT_NAME} ${MC_SOURCE_FILES})

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${PROJECT_NAME}> ${MC_DIST_DIR}/$<TARGET_FILE_NAME:${PROJECT_NAME}>
)

list(APPEND MC_LIBS
	glad
	glfw
	imgui
	fmt::fmt
	glm::glm
)

set_target_properties(${PROJECT_NAME} PROPERTIES
	CXX_STANDARD 20
)

target_link_libraries(${PROJECT_NAME} ${MC_LIBS})

target_include_directories(${PROJECT_NAME} PRIVATE
	${CMAKE_CURRENT_LIST_DIR}
	${FONTS_INCLUDE_DIR}
)
