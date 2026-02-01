# CMakeList.txt : CMake project for UEngine, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)
set (CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("UEngine")

include_directories(engine/thirdparty/glm-1.0.1)

# Add source to this project's executable.
set(PROJECT_SOURCE_FILES
  "source/main.cpp"
  "source/Game.h"
  "source/Game.cpp"
  "source/TestObject.h"
  "source/TestObject.cpp"
  "source/Player.h"
  "source/Player.cpp"
)

include_directories(engine/thirdparty/glew/include)
include_directories(engine/thirdparty/stb_image)

# Add the application
include_directories(source)
add_executable(${PROJECT_NAME} ${PROJECT_SOURCE_FILES})

add_subdirectory(engine "${CMAKE_CURRENT_BINARY_DIR}/eng_build")
include_directories(engine/source)




# Link all engine library
target_link_libraries(${PROJECT_NAME} 
    Engine
)



if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET UEngine PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
