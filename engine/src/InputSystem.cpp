#include "InputSystem.h"
#include <OgreBitwise.h>
#include <SDL2/SDL.h>

InputSystem::InputSystem() {}

InputSystem::~InputSystem() {}

void InputSystem::beginFrame() {
    previousKeys = currentKeys;
    mouseDX = mouseDY = 0;
}

// novas implementações TECLADO
bool InputSystem::keyPressed(const OgreBites::KeyboardEvent& evt)
{
    Key key = mapOgreKey(evt.keysym.sym);
    currentKeys[key] = true;
    return true;
}
bool InputSystem::keyReleased(const OgreBites::KeyboardEvent& evt)
{
    Key key = mapOgreKey(evt.keysym.sym);
    currentKeys[key] = false;
    return true;
}

// novas implementações MOUSE
bool InputSystem::mouseMoved(const OgreBites::MouseMotionEvent& evt)
{
    mouseX = evt.x;
    mouseY = evt.y;
    mouseDX = evt.xrel;
    mouseDY = evt.yrel;
    return true;
}
bool InputSystem::mousePressed(const OgreBites::MouseButtonEvent& evt)
{
    mouseButtons[evt.button] = true;
    return true;
}
bool InputSystem::mouseReleased(const OgreBites::MouseButtonEvent& evt)
{
    mouseButtons[evt.button] = false;
    return true;
}

int InputSystem::getMouseX() const { return mouseX; }
int InputSystem::getMouseY() const { return mouseY; }
int InputSystem::getMouseDeltaX() const { return mouseDX; }
int InputSystem::getMouseDeltaY() const { return mouseDY; }

bool InputSystem::isMouseButtonDown(MouseButton button) const {
    return mouseButtons[static_cast<int>(button)];
}

Key InputSystem::mapOgreKey(OgreBites::Keycode key)
{
    switch (key) {
        case SDLK_w: return Key::W;
        case SDLK_a: return Key::A;
        case SDLK_s: return Key::S;
        case SDLK_d: return Key::D;
        case SDLK_SPACE: return Key::Space;
        case SDLK_ESCAPE: return Key::Escape;
        default: return Key::Unknown;
    }
}

bool InputSystem::isKeyDown(Key key) const {
    auto it = previousKeys.find(key);
    return it != previousKeys.end() && it->second;
}

bool InputSystem::isKeyPressed(Key key) const {
    auto current = currentKeys.find(key);
    auto previous = previousKeys.find(key);

    bool currDown = (current != previousKeys.end() && current->second);
    bool prevDown = (previous != previousKeys.end() && previous->second);

    return currDown && prevDown;
}