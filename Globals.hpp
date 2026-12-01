#pragma once

#include "AnimationState.hpp"
#include "SimpleScene.hpp"
#include "GameManager.hpp"
#include "InputHandler.hpp"
#include "GameCamera.hpp"
#include "SceneManager.hpp"
#include "SpriteGroup.hpp"
#include "PlatformsGroup.hpp"
#include "ScaffoldsGroup.hpp"
#include "TransitionsGroup.hpp"
#include "CameraGrabbersGroup.hpp"
#include "Conduit.hpp"
#include "Particle.hpp"
#include <vector>

extern AnimationState Idle;
extern AnimationState Jog;
extern AnimationState Turn;
extern AnimationState Fall;
extern AnimationState FallButWithStyle;
extern AnimationState Jump;
extern AnimationState Land;
extern AnimationState Attack;
extern AnimationState LightDamage;

extern SimpleScene MainRoom;
extern SimpleScene OtherRoom;
extern SimpleScene Corridor_Right;
extern SimpleScene Corridor_Left;

extern GameManager Game;
extern InputHandler Input;

extern float screen_fade_alpha;

extern GameCamera Cam;
extern SceneManager SceneMgr;

extern SpriteGroup InpersistentSprites;
extern SpriteGroup Entities;
extern PlatformsGroup Platforms;
extern ScaffoldsGroup Scaffolds;
extern TransitionsGroup Transitions;
extern CameraGrabbersGroup CameraGrabbers;

extern Conduit Player;

extern std::vector<Particle*> Particles;