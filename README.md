# Osspr

**Osspr** is a small prototype extracted from the **Ossuarivm** project.  
It is **not a game**, **not a full engine**, and **not a framework**.  
It is a **map rendering and RTS-style camera test** built on top of **Ogre3D**.

---

## About

Osspr is an experimental prototype used to validate:

- Map loading
- Texture rendering
- RTS-style camera behavior (inspired by *Kenshi*)

This project acts as a **proto-engine layer** that encapsulates Ogre initialization and provides a minimal structure to:

- Load a terrain/map
- Apply textures
- Initialize an RTS-style camera
- Render the scene

There is **no physics**, **no gameplay**, and **no engine architecture yet**.  
This is purely a **rendering and camera sandbox**.

---

## Purpose

The goal of Osspr is to:

- Test the map rendering pipeline
- Validate camera movement and controls
- Experiment with Ogre encapsulation
- Serve as an early foundation for **Ossuarivm engine structure**

---

## Current Features

- Map loading
- Texture rendering
- RTS camera *(pan, move, zoom)*
- Ogre3D encapsulation bootstrap

---

## Not Implemented

- Physics
- Entities / Units
- Gameplay systems
- UI
- Scene streaming
- Engine modularity

---

## Tech

- **C++**
- **Ogre3D**
- **Linux** *(primary development environment)*  
