#include "SceneSystem.h"
#include <OgreSceneManager.h>
#include <OgreEntity.h>
#include <OgreSceneNode.h>
#include <unordered_map>

struct Visual
{
    Ogre::SceneNode* node;
};

static std::unordered_map<SceneSystem::Handle, Visual> visuals;
static Ogre::SceneManager* gSceneMgr = nullptr;

void SceneSystem::setSceneManager(Ogre::SceneManager* mgr) {
    gSceneMgr = static_cast<Ogre::SceneManager*>(mgr);
}

SceneSystem::Handle SceneSystem::createObj(const std::string &objName) {
    auto ent = gSceneMgr->createEntity(objName);
    auto node = gSceneMgr->getRootSceneNode()->createChildSceneNode();
    node->attachObject(ent);

    Handle h = nexHandle++;
    visuals[h] = { node };
    return h;
}

void SceneSystem::setPosition(Handle h, float x, float y, float z) {
    visuals[h].node->setPosition(x, y, z);
}

void SceneSystem::destroyObj(Handle h) {
    gSceneMgr->destroySceneNode(visuals[h].node);
    visuals.erase(h);
}
