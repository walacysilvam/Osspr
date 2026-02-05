
#pragma once
#include <OGRE/Bites/OgreInput.h>
#include <unordered_map>


enum class Key
{
    W, A, S, D,
    Space,
    Escape,
    Unknown,
};

enum class MouseButton
{
    Left,
    Right,
    Middle,
};

class InputSystem : public OgreBites::InputListener
{
public:
    InputSystem();
    ~InputSystem();

    void beginFrame(); // substitui update()

    //      DESATIVADOS
    bool isKeyDown(Key key) const;
    bool isKeyPressed(Key key) const;
    //bool isKeyReleased(Key key) const;

    int getMouseX() const;
    int getMouseY() const;
    int getMouseDeltaX() const;
    int getMouseDeltaY() const;

    bool isMouseButtonDown(MouseButton button) const;

    // Ogre callbacks
    bool keyPressed(const OgreBites::KeyboardEvent& evt) override;
    bool keyReleased(const OgreBites::KeyboardEvent& evt) override;
    bool mouseMoved(const OgreBites::MouseMotionEvent& evt) override;
    bool mousePressed(const OgreBites::MouseButtonEvent& evt) override;
    bool mouseReleased(const OgreBites::MouseButtonEvent& evt) override;

private:
    Key mapOgreKey(OgreBites::Keycode key);

    std::unordered_map<Key, bool> currentKeys;
    std::unordered_map<Key, bool> previousKeys;

    bool mouseButtons[3]{};
    int mouseX = 0, mouseY = 0;
    int mouseDX = 0, mouseDY = 0;
};