#pragma once
#include "GraphicSystem.h"
#include "SceneSystem.h"
#include "TerrainSystem.h"
#include <memory>

class Engine
{
public:
    Engine();
    ~Engine() = default;

    void init();
    void shutdown() const;

private:
    std::unique_ptr<GraphicSystem> graphics;
    SceneSystem sceneSystem;
    TerrainSystem terrain;
};