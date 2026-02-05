#pragma once
#include <string>
#include <cstdint>
#include "SceneSystem.h"
#include "OgreSceneManager.h"

class SceneSystem
{
public:
    using Handle = uint32_t;

    Handle createObj(const std::string& objName);
    void setPosition(Handle h, float x, float y, float z);
    void destroyObj(Handle h);

    void setSceneManager(Ogre::SceneManager* mgr);

private:
    Handle nexHandle = 1;
};