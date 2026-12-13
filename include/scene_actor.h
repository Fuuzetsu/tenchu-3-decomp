#pragma once

#include "stage.h"

void removeScenePlayer(Actor *actor);
int scenePlayerFinished(Actor *actor);
int activateScenePlayer(Actor *actor);
void drawSceneActor(void *task);
void updateSceneActor(void *task);
Actor *createScenePlayer(short player, const Vec4 *position);
void removeJointActor(Actor *actor);
void loadJointActor(void *task);

template <int Animation, void (*play)(Actor *, int, int)>
void jointAttacker(Actor *actor);
template <int Animation>
void jointVictim(Actor *actor);

struct JointScene : Task {
    Vec4 position;
    Actor *original[3];
    Actor *actors[3];
    short phase, index;
    int unknown4c, unknown50, unknown54;
    int firstShot, secondShot, action;
    ActorFrameEvent *events;
};

extern int jointPlayback, jointLeader;
void updateJointScene(void *task);
void startJointEffect(JointScene *scene, int option);
JointScene *startJointScene(Actor *first, Actor *second, Actor *victim, const Vec4 *position,
                            int action, int firstShot, int secondShot, ActorFrameEvent *events);

extern JointScene *jointScene;
int tryJointKill(Actor *attacker, Actor *victim);
Actor *jointPlayer(int player);
Actor *jointTarget();

void updatePairedScene(void *task);
void startPairedEffect(JointScene *scene, int option);
JointScene *createPairedScene(Actor *first, Actor *second, Actor *victim, const Vec4 *position,
                              int action, int shot, ActorFrameEvent *events);
void damageScenePlayer(Actor *source, unsigned *value);
extern ActorFrameEvent em15PairedEvents[], bs05PairedEvents[];
void pairedLeadAction(Actor *actor);
void pairedHelperAction(Actor *actor);
void pairedVictimAction(Actor *actor);
