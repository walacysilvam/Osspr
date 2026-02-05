#pragma once
#include <OGRE/Ogre.h>
#include <OGRE/Bites/OgreApplicationContext.h>
#include "RTSController.h"
#include <OGRE/OgreSceneManager.h>
#include <OGRE/OgreRenderWindow.h>

#include "InputSystem.h"

class GraphicSystem : public OgreBites::ApplicationContext
{
public:
    GraphicSystem();
    virtual ~GraphicSystem() = default;

    void setup() override;
    void shutdown() override;

    Ogre::SceneManager* getSceneManager() const;
    bool frameRenderingQueued(const Ogre::FrameEvent& evt) override;

private:
    void configureResources();

    InputSystem inputMgr;
    std::unique_ptr<OgreBites::ApplicationContext> context;

    Ogre::RenderWindow* renderWindow = nullptr;
    Ogre::SceneManager* sceneMgr = nullptr;
    Ogre::Camera* mainCamera = nullptr;
    Ogre::SceneNode* cameraNode = nullptr;

    std::shared_ptr<InputSystem> inputSystem;
    std::unique_ptr<RTSController> rtsController;
};