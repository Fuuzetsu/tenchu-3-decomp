#pragma once

#include "game_math.h"
#include "game_state.h"
#include "lighting.h"
#include "attached_body.h"
#include "loadout.h"
#include "input.h"

struct Actor;
typedef void (*ActorAction)(Actor *);

struct ActorAnimation {
    unsigned short offset, bank, modelId;
};

struct ActorFrameEvent;

struct ActorAttachment : AttachedBody {
    int captureTrail;
    ActorAttachment *secondary;
    union {
        struct { Vec4 endpoints[2], previousEndpoints[2]; };
        Vec4 sweep[4];
    };
};

struct ActionBlend {
    unsigned short normal, alternate;
};

struct ActorType {
    unsigned char character, appearance;
    unsigned short category, attachmentId;
    unsigned short clashMinPresses, clashPressRange;
    short clashFollowFrame;
    unsigned short *voices;
    ActionBlend *actionBlends;
    ActorAction *actions;
    ActorAction *behaviors;
    ActorAnimation *animations;
    ActorFrameEvent **eventLists;
    float radius, height;
    float strideOffset;
    float ledgeInset;
    float health;
    float walkSpeed, lockedForwardSpeed, runSpeed, lockedBackSpeed, turnRate, strafeSpeed;
    float sightRange, verticalFov, horizontalFov;
    short contactClass;
    short impactDuration;
    float grabReach;
    short guardDuration, textureSet;
};

struct ActorInputHistory {
    unsigned char **patterns;
    unsigned matches;
    int index, unknown0c;
    union { float headings[16]; unsigned char bytes[64]; };
};

struct AttackWindow {
    short firstFrame, lastFrame, blend;
};

struct AttackSequence {
    union {
        Vec4 trailGoal;
        struct {
            CollisionBody *target;
            float turn;
            union { int animation; unsigned whirlPass; };
            int extraAnimation;
        };
    };
    union { ActorAction readInput; int followFrame; };
    ActorAction nextInput;
    unsigned short delay;
    unsigned short nextPhase;
    unsigned short autoAim, unknown6ee;
    int blend;
    unsigned char unknown6f4[8];
    int startBlend;
    union {
        struct {
            union {
                int counters[4];
                struct {
                    union { int unknown700; CollisionBody *specialTarget; };
                    union { int hookTimer; struct { short timer, step; }; };
                    int unknown708;
                    union {
                        unsigned escapePresses;
                        struct {
                            unsigned char unknown70c, followup;
                            short holdTime;
                        };
                    };
                };
            };
            AttackWindow *nextWindow, *window;
        };
        struct {
            int reserved[2];
            Actor *hookTargets[3];
            short hookRequested;
            union { unsigned short hookSlot, burstSize; };
        };
    };
    float exitTurn, impactTime;
    union { short hitPlayer, musicLimited; };
    short attackPhase;
};

struct DefeatDrops {
    int code;
    float heading, direction;
    int phase;
};

struct StealthMotion {
    unsigned char unknown6d0[0x10];
    Actor *other;
    int unknown6e4;
    int animation, finishAnimation, restoreHeading;
    float heading, unknown6f8, turn;
};

struct BladeClash {
    Actor *opponent;
    int presses, frames, unknown0c;
    int outcome, flashPhase, flashDelay, soundDelay, recovery;
};

struct ActorRevival {
    Vec4 center;
    unsigned char unknown10[6];
    short delay;
    float angle;
    int attempt;
    Vec4 destination;
    float heading;
    short useRing;
};

struct ActorImpact {
    Vec4 offset;
    union { CollisionBody *source; Actor *attacker; };
    short category, reactionDelay;
    float angle;
    unsigned char unknown6ec[8], reaction, unknown6f5;
    union { short impactFrame, holdCycles; };
    unsigned char unknown6f8[4];
    int knockedDown;
    union { float drift, grabHeading; };
    union { int delay, landingPhase; };
    ActorAction landing;
    union { unsigned count, escapePresses; };
    float launchOffset;
    int launchAnimation;
    int fallAnimation, downAnimation, getUpAnimation;
};

struct JumpProfile {
    float lift, gravity, speed, drag;
};

struct ActorJump {
    enum { NoForwardDrift = 16 };
    unsigned char unknown00[0x10];
    float wallHeading;
    unsigned char unknown14[12];
    int animation;
    float startHeight;
    unsigned char unknown28[0x10];
    int blendFrames;
    unsigned flags;
    union { int turnPhase, firePhase; };
    int unknown44;
    JumpProfile *profile;
};

struct PassageMotion {
    Vec4 explosion;
    float viewX, viewZ, viewDistance;
    int delay;
    float heading, distance, speed;
    short soundIndex, blasts;
    Actor *guard;
    float elapsed;
};

struct ActorFall {
    unsigned char unknown00[0x24];
    float startHeight;
};

struct WallCling {
    short box, alignmentTime;
    union { short alignmentPhase, flipFrame; };
    short direction;
    float heading, turn;
    float entryHeading, unknown14;
    int animation;
    signed char edgeDelay, unknown1d;
    union { short state, reverseViewFrame; };
    float targetHeading;
    float jumpSpeed, jumpDirection;
    unsigned char unknown2c[8];
    short ahead, missingFrames, viewDelay, lastDirection;
};

struct WallKickMotion {
    Vec4 direction;
    float heading;
    unsigned char unknown14[0x14];
    float pitch;
    unsigned char unknown2c[0x20];
    float speed;
};

struct LedgeGrab {
    Vec4 position;
    float heading;
    float turnStep, turned, turnTotal;
    short axisAligned, aligned;
    short dropPhase, dropTime;
    short wall, corner;
    float targetHeading;
    float slideHeading;
    int canRelease;
    short releaseDelay;
    signed char atEnd, blockedSides;
    int unknown3c;
    short smallFace, terrain;
};

// Throwing from cover keeps the wall state in the first 64 bytes.
struct ItemMotion {
    unsigned char work[0x28];
    float recovery;
    unsigned char unknown2c[8];
    union { int applied, aimTime; };
    unsigned char unknown38[8];
    short cancelBlend, blendFrames;
    unsigned short item;
    short side;
    int unknown48;
    union { struct WorldItem *dart; struct WeaponEffect *arrow; };
    short animation, resumeAnimation, resumeAction, showFrame;
    unsigned short releaseFrame;
    short code, resumeState, unknown5e;
};

struct GrappleTarget {
    Vec4 position;
    Vec4 direction;
    float unknown20;
    float progress, range, heading;
    unsigned surface;
    int timer;
    float targetHeight;
};

struct GuardConversation {
    unsigned char unknown00[0x1a];
    unsigned short gesture;
    unsigned char unknown1c[12];
    int pause;
    unsigned char unknown2c[18];
    short frame;
    unsigned char unknown40[16];
    short visibleFrames;
};

struct PlayerStride {
    float heading, turn;
    short gait, slowerFrames;
    float speed, strafeHeading;
    Actor *target;
    short aligned;
};

struct EvasionMotion {
    float speed, unknown04, heading, relative;
};

struct IdleRipples {
    int time24, time29, active24, active29;
};

struct BackwardStep {
    int *animations, *actions;
    float turn;
};

struct WalkingMotion {
    float speed, turn;
    int brakingFrames;
};

struct WarpMotion {
    float speed, unknown04, heading, offset;
    Vec4 destination, displacement;
    float facing;
    union {
        unsigned short lock;
        struct { short point, group; };
    };
};

struct AttackBody : CollisionBody {
    Vec4 direction;
    Actor *owner;
};

struct AttackPulse : AttackBody {
    union {
        struct WaveRibbon *ribbon;
        struct FlyingOfuda *effect;
        struct Enchantment *enchantment;
        struct Hadou *hadou;
        struct IceEffect *ice;
    };
    union { short hit, stopped; };
    union { short triggered, ringIndex; };
    float speed, distance;
    float hadouParameter;
    short phase, timer;
};

struct Actor : CollisionBody {
    ModelLighting lighting;
    unsigned char unknown238[0x20];
    Vec4 stagePosition;
    Vec4 previousPosition;
    Vec4 movement;
    Vec4 anchorA, anchorB;
    Vec4 landingPosition;
    Vec4 routeTarget;
    Vec4 homePosition;
    Vec4 localAnchor;
    Vec4 contactNormal;
    unsigned short requests;
    short phase, phaseFrame;
    union { short releasePhase, attackVariant; };
    int cameraMode;
    union { int shotId, warningDelay; };
    ActorAction preAction;
    ActorAction updateAction;
    ActorAction postAction;
    ActorAction behavior;
    int animation;
    unsigned flags, stateFlags;
    union { struct WorldItem *interactionItem; struct CaltropGroup *caltrops; struct SpreadGroup *spread; };
    int action, previousAction;
    ActorType *type;
    ActorAnimation *sharedAnimations;
    unsigned buttons, recentButtons, pressedButtons;
    float stickHeading;
    StickAxes stickAxes;
    short stickSpeed;
    signed char buttonBWindow, buttonBDelay;
    float offsetGoal, forwardOffset, offsetStep;
    float turnGoal, turnStep, turned;
    float viewHeight;
    ActorAttachment *attachment;
    float dropAcceleration, speedDecay;
    float dropSpeed;
    float slideSpeed;
    Task *strengthAura;
    short effectTimer, effectDelay, strengthTime, appearanceTimer, fadeTimer;
    unsigned short viewType;
    unsigned char surface, landingBlend;
    unsigned char statusFlags;
    unsigned char playerIndex;
    int animationEndFrame;
    union { Actor *effectSource, *baitOwner; };
    union { float grappleHeight, launchHeading, chargeTime, thrustTime; };
    union { float jumpHeading, lastStickHeading; };
    unsigned char lockPhase, stageResponse;
    short enemyItemCode;
    struct Camera **cameraSlot;
    float carryX, carryZ;
    int actorSerial;
    AttackPulse attackBody;
    Actor *lockTarget;
    Actor *shotSubject;
    union { Actor *shotTarget; CollisionBody *impactSource; };
    Actor *lastAttacker;
    ActorAnimation *animations;
    ActionBlend *actionBlends;
    Actor *partner;
    int pairedAction;
    float viewHeading;
    struct DirectionHistory *directions;
    unsigned queuedInput;
    short guardTime, guardFrame;
    float stickCameraHeading;
    float recoilPhase;
    union { short stanceTime, shotsLeft, wrathTimer, blastDelay, ceilingCost, dashCount, defeatDelay, stealthFlash, unpairFrame, enemyDelay, grabTimer, pullFrames, alignTime, fallDelay, slideTime, scrollDelay, trapTime, repeatHit; };
    short eventIndex;
    union { ActorFrameEvent *events; struct ProjectileAction *projectile; };
    unsigned short actorIndex;
    unsigned short enemyId, alertState, unknown4ca;
    unsigned combatFlags;
    unsigned enemyFlags;
    union { Task *goldAura; struct EnemyCommand **enemyScripts; };
    unsigned short commandIndex;
    union { short goldTime, commandTime; };
    union { unsigned short commandId, whiteButtonLatched; };
    union { unsigned short scriptIndex, usingCamouflage; };
    unsigned scriptFlags;
    union { float routeHeading, ukemiHeading; };
    float homeRadiusSquared;
    float alertRange;
    float targetDistance;
    union { Actor *original, *enemyTarget; };
    int unknown4f8;
    unsigned short behaviorPhase;
    union { short behaviorFrame; unsigned short clashAttempt, resumeSearchPhase; };
    int behaviorTimer, obstacleTimer;
    union { int routeStep, holdCameraHeading; };
    unsigned behaviorInput;
    unsigned noticedFallen;
    unsigned short enemyVariant, enemyMode;
    float playerDistance[2];
    float hoverGround, unknown524;
    union { short commandCounter, emergencyItem, advanceToPoint; };
    short emergencyItemChosen, unknown52c, unknown52e;
    // Reset on setup and decremented while updating the enemy. No positive write is known.
    short unusedCountdown;
    union { short blockedFrames, holdTicks; };
    short recoveryFrames, unknown536;
    unsigned hitFlags;
    short lostTargetFrames, alertHistory, knockdownTime;
    signed char ateBait, removeRequested;
    int areaLayer;
    float hoverOffset;
    short unknown54c, ceilingStamina;
    unsigned short actionItemCode;
    short puppetTimer;
    unsigned char unknown554[2];
    unsigned char effectFlags, behaviorId, previousBehavior;
    signed char foot;
    short enrageTime;
    short retreatFrame;
    signed char retreatState;
    unsigned char effectPhase;
    Task *enemyEffects[4];
    union { struct Kumihimo *cord; struct WorldItem *actionItem; };
    float ceilingHeight;
    int collectedFunds;
    int funds;
    unsigned short changeFlags;
    short grabGrace, damageGrace;
    short flameHits;
    CollisionBody *damageSource;
    short damageCategory;
    short areaGrace;
    CollisionResult groundContact;
    ActorInputHistory inputHistory;
    union {
        ActorImpact impact;
        BladeClash clash;
        AttackSequence attack;
        StealthMotion stealth;
        DefeatDrops drops;
        int baitTiming;
        ActorRevival revival;
        ActorFall fall;
        ActorJump jump;
        WarpMotion warp;
        PassageMotion passage;
        struct {
            unsigned char unknown6d0To708[0x38];
            float ceilingDropHeight;
            short warningStrength, warningPhase;
        };
        WalkingMotion walk;
        BackwardStep backward;
        IdleRipples ripples;
        PlayerStride stride;
        EvasionMotion dodge;
        GuardConversation conversation;
        WallKickMotion wallKick;
        WallCling wall;
        struct { int unknown6d0Word, fallState; };
        ItemMotion itemMotion;
        GrappleTarget grapple;
        LedgeGrab ledge;
        struct {
            unsigned char unknown6d0[0x10];
            Actor *grabPartner;
        };
    };
    Loadout bag;
    unsigned eventFlags;
    short actorCut;
    short enemyGroup;
    short eventPhase;
    short relativeDelay;
    unsigned char *eventScript;
    int nextCommand;
    signed char propState[4];
    TaskCallback normalUpdate, normalAlternate;
    struct EventProp *firstProp, *secondProp;
    struct EventPropLight *propLight;
    unsigned char unknown794[12];
    short pathKey, pathCount;
    unsigned char *eventPath;
    Vec4 beforeEventPosition, beforeEventRotation;
    unsigned short speechFlags, mouthKey;
    short speechFrame, speechCut;
    short *speechData;
    unsigned short wasDisguised, eventEquipment;
};

struct Mission : Task {
    unsigned frames;
    unsigned substep, phase;
    unsigned resumePhase;
    unsigned menuChoice, unknown34;
    Task *scene;
    Actor *player, *secondPlayer;
    Task *unknown44;
    float loadProgress;
    unsigned resultFlags;
    signed char sceneReady, unknown51[3];
    int loadingScreen;
    short idleSeconds, limitSeconds;
    signed char skipIntro, retries, nextMode, titleCycle;
};

struct StageBox {
    float minX, maxX;
    float maxY, minY;
    float maxZ, minZ;
};

struct AreaMap {
    float width, layerHeight, minZ;
    float cellSize, layers;
    float originX, zOffset;
    int unknown1c;
    int layerOffsets[4];  // Relative to the map, -1 for unused layers.
};

extern Mission *mission;
extern Actor *playerActors[2];
extern float healthBeforeChange[2], healthAfterChange[2];
void restoreHealth(unsigned short player);
extern short currentStage;
extern signed char currentArea;
extern AreaMap *areaMaps[16];

signed char lookupArea(const Vec4 *position, signed char map);
signed char stageArea(const Vec4 *position, signed char map);
extern unsigned char loadedAreas[8];
extern unsigned activeAreaMask;
signed char areaIsActive(const Vec4 *position, int *layer);
unsigned char positionIsActive(const Vec4 *position);
signed char stage6Area(const Vec4 *position);
signed char stage7Floor(const Vec4 *position);
signed char stage7Area(const Vec4 *position, int *layer);
int testPlayerBox(const StageBox *box, int inside);
void centerOnBox(const StageBox *box, Vec4 *position, int axis);
int unlockAreaDoor();
void resetDoorLocks();
int stage2ItemAction(int item);
int stage3ItemAction(int item);
int stage4ItemAction(int item);
int defaultItemAction(int item);

extern int stageActive;
extern int (*alternateLighting)(Actor *actor);

void setStageActive(int active);
int stageIsActive();
int useAlternateLighting(Actor *actor);
void updateActorLights(Actor *actor);

enum { EndStage = 1 };
extern unsigned stageSignals;
int isPlayerActor(Actor *actor);
int deathSlotActive(Actor *actor);
void trackDeath(Actor *actor);
Task *createDeathManager();
void startNegative(Actor *actor, unsigned short pause, int frames);
void stopNegative(int player);
Task *createNegative(int player);

void recordNoise(const Vec4 *position, float rangeSquared);
int playerSurfaceFlags(Actor *actor);
void positionPlayerPair(int index);
extern unsigned short actorSerial, playerStatus[2];
extern unsigned controlLocks;
extern short eventBlockers;
struct StageActors {
    Actor *actors[128];
    Actor *nearbyEnemies[2][3];
    unsigned char unknown218[0x28];
    Vec4 noisePosition[4];
    float noiseRangeSquared[4];
    unsigned hitFlags;
    unsigned scriptSignal;
    short unknown298;
    unsigned short alertLevel;
    short unknown29c, unknown29e;
    short noiseTime[4], noiseActive[4];
    short voiceCooldowns[8];
    short count, activeEnemies;
    short defeatedEnemies;
    short unknown2c6, dialogueStarted;
    short playerEventFlags;
    short pairedAttackDelay, puppetActive;
    short dogTimer, unknown2d2;
    signed char groupActive[4];
    signed char noiseIndex;
    unsigned char playerLockFlags;
    signed char jointSceneActive;
    signed char dogActive;
};

extern StageActors stageActors;
extern Actor *defeatSource;
extern signed char stageEventIndex;

int actorBusy(Actor *actor);
int eventEligibility(Actor *actor);
int beginActorEvent(Actor *actor);
void blockActorEvents();
void allowActorEvents();
int actorFacing(Actor *actor);
int stage9Phase();
int defeatState(Actor *actor);
void requestActorAction(Actor *actor, short flags);
int startDefeatShot(Actor *actor, Actor *target, int mode, int shot);
void moveActor(Actor *actor, const Vec4 *position);
void rotateActorAround(Actor *actor, const Vec4 *pivot, float angle);
unsigned char stageMaterial(unsigned char surface);
unsigned char actorMaterial(Actor *actor);
void resetSurfaceView(Actor *actor);
unsigned actorState(Actor *actor);
int actorEffectLevel(Actor *actor);
unsigned char actorEffect(Actor *actor);
void clearActorStatusBit0(Actor *actor);
void clearActorEffect(Actor *actor);
int updateActorTimers(Actor *actor);

// Actor::stateFlags tracks the current action. Concealment also covers
// the hidden part of a revival or passage traversal.
enum ActorStateFlags {
    StateOnWall = 8,
    StateConcealed = 0x800,
    StateWallCamouflage = 0x200000,
    StateOnCeiling = 0x08000000,
    StateLowStance = 0x20000000,
    StateDisguise = 0x40000000
};

// Actor::statusFlags persists after the scroll animation finishes.
enum ActorStatusFlags {
    StatusCamouflaged = 8,
    StatusDisguised = 32
};

enum ActorFlags {
    ActorReady = 1, ActorActive = 2, AnimationBlending = 4, AnimationEnded = 8,
    AnchorsSet = 0x10, AttackActive = 0x1000, ActorInEvent = 0x2000,
    ActorDetached = 0x4000, MovementBlocked = 0x8000, GuardActive = 0x10000, SharedAnimation = 0x8000000,
    ActorLanded = 0x20000,
    ActorRemoved = 0x80000000
};

extern ActorType *actorTypes[];
int activateActor(Actor *actor);
void detachActor(Actor *actor);
void reattachActor(Actor *actor);
void setActorAction(Actor *actor, int action);
void finishActorAction(Actor *actor, unsigned short action);
void releaseActorAnchors(Actor *actor);
void releaseHorizontalAnchors(Actor *actor);
void resetActorAction(Actor *actor, int rate, int alternateRate);
void setActorAnchors(Actor *actor, int unused);
void playActorAnimation(Actor *actor, int animation, int blendFrames);
void playSharedAnimation(Actor *actor, int animation, int blendFrames);
void updateActorAnimation(Actor *actor);
int playFrameEvents(Actor *actor, ActorFrameEvent *events);
void freeAttachment(ActorAttachment *attachment);

void loadPlayer(void *task);
Actor *createPlayer(unsigned char player, short type);
void startPlayerEffects(Actor *actor);
void removePlayer(Actor *actor);
void clearActiveSkills();
ActorAttachment *createAttachment(int id, int mode, ModelLighting *model, Actor *actor);
Task *spawnChangeEffect(const Vec4 *position, int frames);
void setAttachmentVisibility(ModelLighting *model, int visible, int alternate);
void queueHealthDisplay(int mode, Actor *actor, int extended, unsigned flags);
int actorSightBlocked(Actor *actor, Actor *target, int mode);
void setActorBehavior(Actor *actor, int behavior);
float relativeHitAngle(float x, float z, float heading);
Actor *attackOwner(CollisionBody *source);
void recordActorHit(Actor *actor, CollisionBody *source, unsigned flags);
void applyHitReaction(Actor *actor, CollisionBody *source, unsigned damageFlags);

void assignActorSerial(CollisionBody *actor);
int inStage9FinalPhase(Actor *actor);
float turnHeading(float heading, float angle);
void turnActor(Actor *actor, float angle);
void addActorMovement(Actor *actor, float heading, float distance);
void scaleActorMovement(Actor *actor, float heading, float distance, float scale);
void offsetActorMovement(Actor *actor, const Vec4 *offset);
void beginAttack(Actor *actor, float damage, unsigned flags, unsigned mask, short impact);
void endAttack(Actor *actor);
void beginGuard(Actor *actor);
void endGuard(Actor *actor);
void setJointAnchors(Actor *actor);
void setAttackMask(ModelLighting *model, unsigned mask);
void setAttackDamage(ModelLighting *model, Actor *actor, unsigned mask, float damage, unsigned flags);
void requestModelEffect(ModelLighting *model, int enable);
void requestAlternateEffect(ModelLighting *model, int enable);

int stepActorDrop(Actor *actor, float speed, float gravity);
int stepJumpDrop(Actor *actor, float speed, float gravity);
int stepAirAnimation(Actor *actor, float speed, float gravity);
void startActorDrop(Actor *actor);
void finishActorDrop(Actor *actor);
int applyActorDamage(Actor *actor, float damage, CollisionBody *source, unsigned flags);
int damageActor(Actor *actor, float damage, CollisionBody *source);
int damageActor(Actor *actor, float damage, CollisionBody *source, unsigned flags);
void playerKnockdown(Actor *actor);
void enemyKnockdown(Actor *actor);
