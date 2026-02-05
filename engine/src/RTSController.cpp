#include "RTSController.h"
#include <SDL_keycode.h>

RTSController::RTSController(Ogre::RenderWindow *window, Ogre::Camera *camera, Ogre::SceneNode* cameraNd)
: window(window), camera(camera), cameraNd(cameraNd) {
    rayQuery = camera->getSceneManager()->createRayQuery(Ogre::Ray());
}

RTSController::~RTSController() {
    if (rayQuery) {
        camera->getSceneManager()->destroyQuery(rayQuery);
        rayQuery = nullptr;
    }
};

bool RTSController::keyPressed(const OgreBites::KeyboardEvent &evt) {
    switch (evt.keysym.sym) {
        case SDLK_w: moveForward = true; break;
        case SDLK_s: moveBackward = true; break;
        case SDLK_a: turnLeft = true; break;
        case SDLK_d: turnRight = true; break;
        case SDLK_LCTRL: case SDLK_RCTRL: ctrlPressed = true; break;
        default: break;
    }
    return true;
}

bool RTSController::keyReleased(const OgreBites::KeyboardEvent &evt) {
    switch (evt.keysym.sym) {
        case SDLK_w: moveForward = false; break;
        case SDLK_s: moveBackward = false; break;
        case SDLK_a: turnLeft = false; break;
        case SDLK_d: turnRight = false; break;
        case SDLK_LCTRL: case SDLK_RCTRL: ctrlPressed = false; break;
        default: break;
    }
    return true;
}

// Esse metodo é responsavel por capturar o ponto onde
// foi clicado. Ele retornará a posição do clique e pode
// ser usado para controlar o player ou identificar clique
// em objetos do mapa.
bool RTSController::mousePressed(const OgreBites::MouseButtonEvent &evt) {
    if (!camera || !window)
        return true;

    if (evt.button == OgreBites::BUTTON_RIGHT) {
        panning = true;
        return true;
    } else if (evt.button == OgreBites::BUTTON_MIDDLE) {
        rotating = true;
    } else if (evt.button == OgreBites::BUTTON_LEFT) {
        float nx = static_cast<float>(evt.x) / window->getWidth();
        float ny = static_cast<float>(evt.y) / window->getHeight();

        Ogre::Ray ray = camera->getCameraToViewportRay(nx, ny);

        rayQuery->setRay(ray);
        rayQuery->setSortByDistance(true);

        Ogre::RaySceneQueryResult& results = rayQuery->execute();

        for (auto& hit : results) {
            if (!hit.movable)
                continue;

            Ogre::Vector3 worldPos = ray.getPoint(hit.distance);

            Ogre::LogManager::getSingleton().logMessage(
                "[RTSController] Clique em: " +
                Ogre::StringConverter::toString(worldPos)
            );

            // Depois
            // - hit.movable->getName()
            // - hit.movable->getMovableType()


            break; // pega o primeiro hit válido
        }
    }

    return true;
}

bool RTSController::frameRenderingQueued(const Ogre::FrameEvent &evt) {
    if (!camera) return true;
    Ogre::Vector3 forward = cameraNd->getOrientation() * Ogre::Vector3::NEGATIVE_UNIT_Z;
    Ogre::Vector3 right   = cameraNd->getOrientation() * Ogre::Vector3::UNIT_X;

    constexpr float speed = 20.0f;
    Ogre::Vector3 move = Ogre::Vector3::ZERO;

    if (moveForward)  move += forward * speed;
    if (moveBackward) move -= forward * speed;;
    if (turnRight)    move += right * speed;
    if (turnLeft)     move -= right * speed;


    cameraNd->translate(move, Ogre::Node::TS_WORLD);

    return true;
}

bool RTSController::mouseReleased(const OgreBites::MouseButtonEvent& evt) {
    if (evt.button == OgreBites::BUTTON_RIGHT) {
        panning = false;
    }

    if (evt.button == OgreBites::BUTTON_MIDDLE) {
        rotating = false;
    }
    return true;
}

bool RTSController::mouseMoved(const OgreBites::MouseMotionEvent& evt) {
    if (!cameraNd) return true;
    // -- pan --
    if (panning) {
        constexpr float panSpeed = 0.3f;
        Ogre::Vector3 right = cameraNd->getOrientation() * Ogre::Vector3::UNIT_X;
        Ogre::Vector3 up    = cameraNd->getOrientation() * Ogre::Vector3::UNIT_Y;

        cameraNd->translate(
            (-right * evt.xrel + up * evt.yrel) * panSpeed,
            Ogre::Node::TS_WORLD
        );
    }

    // -- rotation --
    if (rotating) {
        // Yaw no mundo (gira no eixo Y global)
        cameraNd->yaw(Ogre::Degree(-evt.xrel * yawSpeed), Ogre::Node::TS_WORLD);
        // yaw já foi aplicado acima
        cameraNd->pitch(
            Ogre::Degree(-evt.yrel * pitchSpeed),
            Ogre::Node::TS_LOCAL
        );
    }

    return true;
}

bool RTSController::mouseWheelRolled(const OgreBites::MouseWheelEvent &evt) {
    if (!cameraNd)
        return true;

    float zoomDelta = evt.y * (ctrlPressed ? CTRL_ZOOM_SENSITIVITY : ZOOM_SENSITIVITY);

    Ogre::Vector3 pos = cameraNd->getPosition();
    pos.y -= zoomDelta;

    pos.y = Ogre::Math::Clamp(pos.y, ZOOM_MIN, ZOOM_MAX);
    cameraNd->setPosition(pos);

    return true;
}