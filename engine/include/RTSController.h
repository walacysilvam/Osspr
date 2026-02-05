#pragma once
#include <Ogre.h>
//#include <OGRE/Bites/>
//#include <memory>
#include "InputSystem.h"

class RTSController : public OgreBites::InputListener, public Ogre::FrameListener
{
public:
    RTSController(Ogre::RenderWindow* window, Ogre::Camera* camera, Ogre::SceneNode* cameraNd);
    ~RTSController() override;

    bool keyPressed(const OgreBites::KeyboardEvent& evt) override;
    bool keyReleased(const OgreBites::KeyboardEvent& evt) override;
    bool mousePressed(const OgreBites::MouseButtonEvent& evt) override;
    bool mouseReleased(const OgreBites::MouseButtonEvent& evt) override;
    bool mouseMoved(const OgreBites::MouseMotionEvent& evt) override;
    bool mouseWheelRolled(const OgreBites::MouseWheelEvent &evt) override;
    bool frameRenderingQueued(const Ogre::FrameEvent &evt) override;

    //void setCamera(Ogre::Camera* camera);

private:
    Ogre::Camera* camera;
    Ogre::SceneNode* cameraNd;
    Ogre::RenderWindow* window;
    Ogre::RaySceneQuery* rayQuery = nullptr;

    bool moveForward{false}, moveBackward{false}, turnLeft{false}, turnRight{false};
    float zoomSpeed{0.0f};
    const float ZOOM_SENSITIVITY{80.0F};
    const float ZOOM_MIN{100.0f};
    const float ZOOM_MAX{3000.0f};
    const float CTRL_ZOOM_SENSITIVITY{5.0f};
    bool ctrlPressed{false};
    bool panning{false};

    bool rotating{false};
    float yawSpeed  = 0.15f;
    float pitchSpeed = 0.15f;
    float currentPitch = 0.0f;

    const float MIN_PITCH = Ogre::Degree(-80).valueDegrees();
    const float MAX_PITCH = Ogre::Degree(-15).valueDegrees();
};
