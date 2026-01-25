# CMakeList.txt : CMake project for UEngine, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("Engine")

# Add source to this project's executable.
#add_executable (UEngine "source/UEngine.cpp" "source/UEngine.h")
set(PROJECT_SOURCE_FILES
  "source/UEngine.cpp"
  "source/UEngine.h"
  "source/Application.h" 
  "source/Application.cpp"
  "source/input/InputManager.h"
  "source/input/InputManager.cpp"
  "source/graphics/GraphicsAPI.cpp"
  "source/graphics/GraphicsAPI.h"
  "source/graphics/ShaderProgram.h"
  "source/graphics/ShaderProgram.cpp"
  "source/graphics/VertexLayout.h"
  "source/render/Material.h"
  "source/render/Material.cpp"
  "source/render/Mesh.h"
  "source/render/Mesh.cpp"
  "source/render/RenderQueue.h"
  "source/render/RenderQueue.cpp"
  "source/scene/GameObject.h"
  "source/scene/GameObject.cpp"
  "source/scene/Scene.h"
  "source/scene/Scene.cpp"
  "source/scene/Component.h"
  "source/scene/Component.cpp"
  "source/scene/components/MeshComponent.h"
  "source/scene/components/MeshComponent.cpp"
  "source/scene/components/CameraComponent.h"
  "source/scene/components/CameraComponent.cpp"
  "source/scene/components/PlayerControllerComponent.h"
  "source/scene/components/PlayerControllerComponent.cpp"

)

# Add the application
include_directories(source)
add_library(${PROJECT_NAME} ${PROJECT_SOURCE_FILES})

# Add GLFW library
add_subdirectory(thirdparty/glfw-3.4 "${CMAKE_CURRENT_BINARY_DIR}/glfw_build")
include_directories(thirdparty/glfw-3.4/include)

# Add Glew library
add_compile_definitions(GLEW_NO_GLU)
set(BUILD_UTILS OFF CACHE BOOL "utilities" FORCE)
add_subdirectory(thirdparty/glew/build/cmake "${CMAKE_CURRENT_BINARY_DIR}/glew_build")
include_directories(thirdparty/glew/include)
set_property(TARGET glew_s PROPERTY FOLDER GLEW)
set_property(TARGET glew PROPERTY FOLDER GLEW)

# Add GLM library
add_subdirectory(thirdparty/glm-1.0.1/glm)
include_directories(thirdparty/glm-1.0.1)

# Link all thirdparty libraries
target_link_libraries(${PROJECT_NAME} 
    glfw 
    glew_s
    glm
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET UEngine PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
