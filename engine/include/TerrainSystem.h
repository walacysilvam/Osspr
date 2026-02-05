#pragma once
#include <OGRE/Ogre.h>
#include <OGRE/Terrain/OgreTerrain.h>
#include <OGRE/Terrain/OgreTerrainGroup.h>
#include <memory>

class TerrainSystem
{
public:
    TerrainSystem();
    ~TerrainSystem();

    void setup(Ogre::SceneManager* sceneMgr);
    Ogre::TerrainGroup::RayResult rayIntersects(const Ogre::Ray& ray) const;

private:
    void configureDefaults();
    void defineTerrain();
    void applyBlendMaps();

    Ogre::SceneManager* sceneMgr = nullptr;

    std::unique_ptr<Ogre::TerrainGlobalOptions> terrainGlobals;
    std::unique_ptr<Ogre::TerrainGroup> terrainGroup;
};