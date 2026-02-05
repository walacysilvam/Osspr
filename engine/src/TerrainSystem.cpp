#include "TerrainSystem.h"
#include <OGRE/OgreSceneManager.h>
#include <OGRE/OgreImage.h>
#include <vector>
#include <iostream>

TerrainSystem::TerrainSystem() = default;
TerrainSystem::~TerrainSystem() = default;

void TerrainSystem::setup(Ogre::SceneManager* mgr) {
    sceneMgr = mgr;

    terrainGlobals = std::make_unique<Ogre::TerrainGlobalOptions>();
    terrainGlobals->setMaxPixelError(8);
    terrainGlobals->setCompositeMapDistance(1000000);

    terrainGroup = std::make_unique<Ogre::TerrainGroup>(
        sceneMgr,
        Ogre::Terrain::ALIGN_X_Z,
        513,
        12000.0f
    );

    terrainGroup->setOrigin(Ogre::Vector3::ZERO);

    configureDefaults();
    defineTerrain();

    terrainGroup->loadAllTerrains(true);
    applyBlendMaps();
    terrainGroup->freeTemporaryResources();
}

void TerrainSystem::configureDefaults() {
    Ogre::Terrain::ImportData& imp = terrainGroup->getDefaultImportSettings();
    imp.terrainSize = 513;
    imp.worldSize = 12000;
    imp.inputScale = 1000;
    imp.minBatchSize = 33;
    imp.maxBatchSize = 65;

    imp.layerList.resize(2);

    // camada base - grama provisoria
    imp.layerList[0].worldSize = 250;
    imp.layerList[0].textureNames.push_back("GrassGround.jpg");
    imp.layerList[0].textureNames.push_back("GrassGround_Normal.png");

    //rochas
    imp.layerList[1].worldSize = 200;
    imp.layerList[1].textureNames.push_back("rocks_ground_diff_.jpg");
    imp.layerList[1].textureNames.push_back("rocks_ground_nor.png");

}

void TerrainSystem::defineTerrain() {
    Ogre::Image image;
    image.load("mapa.png",
        Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

    terrainGroup->defineTerrain(0, 0, &image);
    terrainGroup->loadAllTerrains(true);
}


Ogre::TerrainGroup::RayResult TerrainSystem::rayIntersects(const Ogre::Ray& ray) const {
    if (!terrainGroup) {
        return Ogre::TerrainGroup::RayResult(false, nullptr, Ogre::Vector3::ZERO);
    }
    return terrainGroup->rayIntersects(ray);
}

void TerrainSystem::applyBlendMaps()
{
    Ogre::Terrain* terrain = terrainGroup->getTerrain(0, 0);
    if (!terrain) {
        std::cerr << "[TerrainSystem] Terrain nao criado\n";
        return;
    }

    Ogre::TerrainLayerBlendMap* blendMap = terrain->getLayerBlendMap(1);

    float minHeight = 120.0f;
    float fadeDist  = 80.0f;
    float* pBlend = blendMap->getBlendPointer();

    for (Ogre::uint16 y = 0; y < terrain->getLayerBlendMapSize(); ++y) {
        for (Ogre::uint16 x = 0; x < terrain->getLayerBlendMapSize(); ++x) {

            Ogre::Real tx, ty;
            blendMap->convertImageToTerrainSpace(x, y, &tx, &ty);

            float height = terrain->getHeightAtTerrainPosition(tx, ty);
            float val = (height - minHeight) / fadeDist;
            val = Ogre::Math::Clamp(val, 0.0f, 1.0f);

            *pBlend++ = val;
        }
    }

    blendMap->dirty();
    blendMap->update();
    terrainGroup->freeTemporaryResources();
}
