#include "Globals.hpp"
#include "Constants.hpp"
#include "AnimationFuncs.hpp"
#include "Scenes.hpp"

AnimationState Idle("Idle", -1, true, { Idle_afunc });
AnimationState Jog("Jog", 0, true, { Jog_afunc });
AnimationState Turn("Turn", 1, false, { Turn_afunc });
AnimationState Fall("Fall", -1, true, { Fall_afunc });
AnimationState FallButWithStyle("FallButWithStyle", 0, true, {});
AnimationState Jump("Jump", 10, true, { Jump_afunc });
AnimationState Land("Land", 5, true, { Land_afunc });
AnimationState Attack("Attack", 20, false, { Attack_afunc });
AnimationState LightDamage("LightDamage", 100, false, { LightDamage_afunc });

SimpleScene MainRoom(MainRoom_sfunc);
SimpleScene OtherRoom(OtherRoom_sfunc);
SimpleScene Corridor_Right(Corridor_Right_sfunc);
SimpleScene Corridor_Left(Corridor_Left_sfunc);

GameManager Game;
InputHandler Input;

float screen_fade_alpha = 0.0f;

GameCamera Cam({ WIDTH / 2.0f, HEIGHT / 2.0f }, { WIDTH / 2.0f, HEIGHT / 2.0f });
SceneManager SceneMgr;

SpriteGroup InpersistentSprites;
SpriteGroup Entities;
PlatformsGroup Platforms;
ScaffoldsGroup Scaffolds;
TransitionsGroup Transitions;
CameraGrabbersGroup CameraGrabbers;

Conduit Player({ { WIDTH / 2.0f, HEIGHT / 2.0f }, { 0.0f, 0.0f }, "right" }, AnimationHandler(&Idle));

std::vector<Particle*> Particles;