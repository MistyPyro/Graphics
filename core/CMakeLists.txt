file(
 GLOB_RECURSE CORE_INC CONFIGURE_DEPENDS
 RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
 *.h *.hpp
)

file(
 GLOB_RECURSE CORE_SRC CONFIGURE_DEPENDS
 RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
 *.c *.cpp
)

set(CORE_INC_DIR
 ${CMAKE_CURRENT_SOURCE_DIR}
 CACHE PATH "CORE INCLUDE SOURCE PATH"
)

add_library(core STATIC ${CORE_SRC} ${CORE_INC} "Aaron/Texture2D.h" "Aaron/Texture2D.cpp" "Aaron/Mesh.h" "Aaron/MeshGenerator.h" "Aaron/Vertex.h" "Aaron/Mesh.cpp" "Aaron/MeshGenerator.cpp" "Aaron/FrameBuffer.h" "Aaron/FrameBuffer.cpp" "Aaron/CityGenerator.h" "Aaron/CityGenerator.cpp" "Aaron/Car.h" "Aaron/Car.cpp" "Aaron/TrafficManager.h" "Aaron/TrafficManager.cpp" "Aaron/Pedestrian.h" "Aaron/Pedestrian.cpp")

find_package(OpenGL REQUIRED)

target_link_libraries(core PUBLIC IMGUI glm assimp)

install (TARGETS core DESTINATION lib)
install (FILES ${CORE_INC} DESTINATION include/core)

