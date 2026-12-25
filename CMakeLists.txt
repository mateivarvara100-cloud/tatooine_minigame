cmake_minimum_required(VERSION 3.24)
project(PGproject LANGUAGES C CXX)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw GIT_REPOSITORY https://github.com/glfw/glfw.git GIT_TAG 3.4 GIT_SHALLOW ON)
FetchContent_Declare(glm GIT_REPOSITORY https://github.com/g-truc/glm.git GIT_TAG 1.0.1 GIT_SHALLOW ON)
FetchContent_Declare(glew GIT_REPOSITORY https://github.com/Perlmint/glew-cmake.git GIT_TAG glew-cmake-2.2.0 GIT_SHALLOW ON)
FetchContent_MakeAvailable(glfw glm glew)

add_executable(PGproject
	PGproject/main.cpp
	PGproject/Aparare.cpp
	PGproject/biblioteci_sunet.cpp
	PGproject/Camera.cpp
	PGproject/Captura.cpp
	PGproject/Efecte.cpp
	PGproject/Hud.cpp
	PGproject/Mesh.cpp
	PGproject/Misiune.cpp
	PGproject/Model3D.cpp
	PGproject/Navigatie.cpp
	PGproject/Nisip.cpp
	PGproject/Postprocesare.cpp
	PGproject/Resurse.cpp
	PGproject/Santinela.cpp
	PGproject/Scut.cpp
	PGproject/Shader.cpp
	PGproject/SkyBox.cpp
	PGproject/Sunet.cpp
	PGproject/stb_image.cpp
	PGproject/tiny_obj_loader.cpp
)
target_compile_features(PGproject PRIVATE cxx_std_20)
target_compile_definitions(PGproject PRIVATE GLEW_STATIC GLM_ENABLE_EXPERIMENTAL)
target_link_libraries(PGproject PRIVATE glfw glm::glm libglew_static)
if(UNIX)
	target_link_libraries(PGproject PRIVATE ${CMAKE_DL_LIBS} pthread m)
endif()

if(MSVC)
	target_compile_options(PGproject PRIVATE /W3 /utf-8 /MP)
	set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT PGproject)
endif()

enable_testing()
add_executable(test_misiune tests/test_misiune.cpp PGproject/Misiune.cpp)
add_executable(test_lupta tests/test_lupta.cpp PGproject/Navigatie.cpp PGproject/Santinela.cpp)
add_executable(test_aparare tests/test_aparare.cpp PGproject/Aparare.cpp PGproject/Navigatie.cpp PGproject/Santinela.cpp)
foreach(test misiune lupta aparare)
	target_compile_features(test_${test} PRIVATE cxx_std_20)
	target_compile_definitions(test_${test} PRIVATE GLM_ENABLE_EXPERIMENTAL)
	target_link_libraries(test_${test} PRIVATE glm::glm)
	if(MSVC)
		target_compile_options(test_${test} PRIVATE /W3 /utf-8)
	endif()
	add_test(NAME ${test} COMMAND test_${test})
endforeach()
