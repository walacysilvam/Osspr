cmake_minimum_required(VERSION 4.1)
project(Osspr)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Procurar Ogre usando CONFIG
find_package(OGRE REQUIRED COMPONENTS Bites CONFIG)
find_package(SDL2 REQUIRED)
message(STATUS "Ogre version: ${OGRE_VERSION}")

# Inclui headers da engine e do Ogre
include_directories(
        ${OGRE_INCLUDE_DIRS}
        ${CMAKE_SOURCE_DIR}/include
        engine/include
        assets/
)

# Executável principal
add_executable(Osspr main.cpp
        engine/src/GraphicSystem.cpp
        engine/src/InputSystem.cpp
        engine/src/Engine.cpp
        engine/src/SceneSystem.cpp
        engine/src/TerrainSystem.cpp
        engine/src/RTSController.cpp
)

# Linka Ogre
target_link_libraries(Osspr PRIVATE OgreBites OgreRTShaderSystem)
# Linka SDL2
target_link_libraries(Osspr
    PRIVATE
        SDL2::SDL2
        SDL2::SDL2main
)

# Dependências do Linux
if(UNIX)
    find_package(X11 REQUIRED)
    target_link_libraries(Osspr PRIVATE ${X11_LIBRARIES}
            OgreBites
            OgreRTShaderSystem
            OgreTerrain
    )
endif()

# Copiar assets para o diretório de build
add_custom_target(copy_assets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/assets
)

add_dependencies(Osspr copy_assets)

