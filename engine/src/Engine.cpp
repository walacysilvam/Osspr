#include "Engine.h"
#include "GraphicSystem.h"
#include "SceneSystem.h"
#include "TerrainSystem.h"

Engine::Engine() {
    graphics = std::make_unique<GraphicSystem>();
    TerrainSystem terrain;
}

void Engine::init()
{
    graphics->initApp();
    sceneSystem.setSceneManager(graphics->getSceneManager());
    terrain.setup(graphics->getSceneManager());

    // entidade teste
    auto h = sceneSystem.createObj("ogrehead.mesh");
    sceneSystem.setPosition(h, 2000, 1200, 2000);

    graphics->getRoot()->startRendering();
}

void Engine::shutdown() const {
    graphics->shutdown();
}