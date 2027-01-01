/*
 * p_physics.c
 *
 * Copyright (c) 2027 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 01/01/2027
 */

#include "p_physics.h"

#include <joltc.h>
#include <stdio.h>

struct PhysicsSystem {
    JPH_TempAllocator *tempAllocator;
    JPH_JobSystem *jobs;
    JPH_ObjectLayerPairFilter *pairFilter;
    JPH_BroadPhaseLayerInterface *broadPhaseLayerInterface;
    JPH_ObjectVsBroadPhaseLayerFilter *broadPhaseLayerFilter;
    JPH_PhysicsSystem *physicsSystem;
    JPH_BodyInterface *bodyInterface;

    JPH_BodyID *ids;
    size_t capacity;
    size_t count;
};

PhysicsSystem *initPhysicsSystem() {
    PhysicsSystem *system = malloc(sizeof(PhysicsSystem));

    JPH_RegisterDefaultAllocator();
    JPH_CreateFactory();
    JPH_RegisterTypes();

    system->tempAllocator = JPH_TempAllocator_CreateDefault();
    system->jobs = JPH_JobSystemThreadPool_Create(NULL);

    system->pairFilter = JPH_ObjectLayerPairFilterTable_Create(2);
    JPH_ObjectLayerPairFilterTable_EnableCollision(system->pairFilter, RIGID_BODY_TYPE_DYNAMIC, RIGID_BODY_TYPE_STATIC);
    JPH_ObjectLayerPairFilterTable_EnableCollision(system->pairFilter, RIGID_BODY_TYPE_STATIC, RIGID_BODY_TYPE_DYNAMIC);
    JPH_ObjectLayerPairFilterTable_EnableCollision(system->pairFilter, RIGID_BODY_TYPE_DYNAMIC,
        RIGID_BODY_TYPE_DYNAMIC);

    system->broadPhaseLayerInterface = JPH_BroadPhaseLayerInterfaceTable_Create(2, 2);
    JPH_BroadPhaseLayerInterfaceTable_MapObjectToBroadPhaseLayer(system->broadPhaseLayerInterface,
        RIGID_BODY_TYPE_STATIC, 0);
    JPH_BroadPhaseLayerInterfaceTable_MapObjectToBroadPhaseLayer(system->broadPhaseLayerInterface,
        RIGID_BODY_TYPE_DYNAMIC, 1);

    system->broadPhaseLayerFilter =
        JPH_ObjectVsBroadPhaseLayerFilterTable_Create(system->broadPhaseLayerInterface, 2, system->pairFilter, 2);

    JPH_PhysicsSystemSettings settings = {0};
    settings.maxBodies = MAX_BODIES;
    settings.maxBodyPairs = MAX_BODY_PAIRS;
    settings.maxContactConstraints = MAX_CONTACTS;
    settings.broadPhaseLayerInterface = system->broadPhaseLayerInterface;
    settings.objectLayerPairFilter = system->pairFilter;
    settings.objectVsBroadPhaseLayerFilter = system->broadPhaseLayerFilter;

    system->physicsSystem = JPH_PhysicsSystem_Create(&settings);
    system->bodyInterface = JPH_PhysicsSystem_GetBodyInterface(system->physicsSystem);

    system->ids = malloc(sizeof(JPH_BodyID) * 16);
    system->capacity = 16;
    system->count = 0;

    return system;
}

void destroyPhysicsSystem(PhysicsSystem *system) {
    for (size_t i = 0; i < system->count; ++i) {
        JPH_BodyInterface_RemoveAndDestroyBody(system->bodyInterface, system->ids[i]);
    }
    JPH_PhysicsSystem_Destroy(system->physicsSystem);
    JPH_ObjectVsBroadPhaseLayerFilter_Destroy(system->broadPhaseLayerFilter);
    JPH_BroadPhaseLayerInterface_Destroy(system->broadPhaseLayerInterface);
    JPH_ObjectLayerPairFilter_Destroy(system->pairFilter);
    JPH_JobSystem_Destroy(system->jobs);
    JPH_TempAllocator_Destroy(system->tempAllocator);
    JPH_UnregisterTypes();
    JPH_DestroyFactory();

    free(system->ids);
    free(system);
}

RigidBody createBoxWithOptions(PhysicsSystem *system, const RigidBodyOptions options) {
    if (system->count + 1 >= MAX_BODIES) return (RigidBody)
    {
        -1
    };

    const JPH_Vec3 half = {options.halfExtents[0], options.halfExtents[1], options.halfExtents[2]};
    const JPH_Vec3 pos = {options.position[0], options.position[1], options.position[2]};

    /* 全 0 四元数 = 未提供 → 用 NULL 让 Jolt 用单位四元数；否则归一化后传入 */
    JPH_Quat jq = {0.0f, 0.0f, 0.0f, 1.0f};
    const JPH_Quat *rot = NULL;
    const float len = sqrtf(options.rotation[0] * options.rotation[0] +
                            options.rotation[1] * options.rotation[1] +
                            options.rotation[2] * options.rotation[2] +
                            options.rotation[3] * options.rotation[3]);
    if (len > 0.0f) {
        jq.x = options.rotation[0] / len;
        jq.y = options.rotation[1] / len;
        jq.z = options.rotation[2] / len;
        jq.w = options.rotation[3] / len;
        rot = &jq;
    }

    JPH_BoxShape *shape = JPH_BoxShape_Create(&half, JPH_DEFAULT_CONVEX_RADIUS);
    JPH_BodyCreationSettings *cs = JPH_BodyCreationSettings_Create3(
        (JPH_Shape *) shape, &pos, rot,
        options.type == RIGID_BODY_TYPE_STATIC ? JPH_MotionType_Static : JPH_MotionType_Dynamic,
        options.type);

    if (options.friction > 0.0f)
        JPH_BodyCreationSettings_SetFriction(cs, options.friction);
    if (options.restitution > 0.0f)
        JPH_BodyCreationSettings_SetRestitution(cs, options.restitution);

    const JPH_BodyID id = JPH_BodyInterface_CreateAndAddBody(
        system->bodyInterface, cs, JPH_Activation_Activate);
    JPH_BodyCreationSettings_Destroy(cs);
    JPH_Shape_Destroy((JPH_Shape *) shape);

    if (system->count >= system->capacity) {
        system->capacity *= 2;
        JPH_BodyID * new = realloc(system->ids, system->capacity * sizeof(JPH_BodyID));
        if (new != NULL) system->ids = new;
    }

    system->ids[system->count++] = id;
    return (RIGID_BODY_TYPE_DYNAMIC ? (RigidBody)
    {
        system->count - 1
    }
    :
    (RigidBody)
    {
        system->count - 1
    }
    )
    ;
}

void stepPhysicsSystem(const PhysicsSystem *system, const float deltaTime) {
    const JPH_PhysicsUpdateError err =
        JPH_PhysicsSystem_Update(system->physicsSystem, deltaTime, 1, system->tempAllocator, system->jobs);
    if (err != JPH_PhysicsUpdateError_None) {
        fprintf(stderr, "physics update error: %d\n", (int) err);
    }
}

void getPositionAndRotation(const PhysicsSystem *system, const RigidBody body,
    vec3 *position, versor *rotation) {
    JPH_RVec3 p;
    JPH_Quat q;
    JPH_BodyInterface_GetPositionAndRotation(system->bodyInterface, system->ids[body.id], &p, &q);
    (*position)[0] = p.x;
    (*position)[1] = p.y;
    (*position)[2] = p.z;
    (*rotation)[0] = q.x;
    (*rotation)[1] = q.y;
    (*rotation)[2] = q.z;
    (*rotation)[3] = q.w;
}

struct Character {
    JPH_CharacterVirtual *handle;
};

Character *createCharacter(PhysicsSystem *system, float height, float radius, vec3 position) {
    if (radius <= 0.0f || height <= 2.0f * radius) return NULL;

    JPH_CapsuleShape *capsule = JPH_CapsuleShape_Create(height * 0.5f - radius, radius);

    JPH_CharacterVirtualSettings settings;
    JPH_CharacterVirtualSettings_Init(&settings);

    JPH_Shape_Destroy((JPH_Shape *) settings.base.shape);
    settings.base.shape = (const JPH_Shape *) capsule;
    settings.base.supportingVolume = (JPH_Plane)
    {
        {
            0.0f, 1.0f, 0.0f
        }
        ,
        -radius
    };
    settings.base.maxSlopeAngle = 45.0f * 3.14159265f / 180.0f;

    settings.innerBodyShape = (const JPH_Shape *) capsule;
    settings.innerBodyLayer = RIGID_BODY_TYPE_DYNAMIC;

    const JPH_RVec3 pos = {position[0], position[1], position[2]};
    const JPH_Quat rot = {0.0f, 0.0f, 0.0f, 1.0f};

    Character *character = malloc(sizeof(Character));
    if (!character) {
        JPH_Shape_Destroy((JPH_Shape *) capsule);
        return NULL;
    }

    character->handle = JPH_CharacterVirtual_Create(&settings, &pos, &rot, 0, system->physicsSystem);
    JPH_Shape_Destroy((JPH_Shape *) capsule);

    if (!character->handle) {
        free(character);
        return NULL;
    }
    return character;
}

void destroyCharacter(PhysicsSystem *system, Character *character) {
    (void) system;
    if (!character) return;
    JPH_CharacterBase_Destroy((JPH_CharacterBase *) character->handle);
    free(character);
}

void setCharacterVelocity(const PhysicsSystem *system, Character *character, vec3 velocity) {
    (void) system;
    const JPH_Vec3 v = {velocity[0], velocity[1], velocity[2]};
    JPH_CharacterVirtual_SetLinearVelocity(character->handle, &v);
}

void updateCharacter(const PhysicsSystem *system, Character *character, float deltaTime) {
    JPH_CharacterVirtual_Update(character->handle, deltaTime, RIGID_BODY_TYPE_DYNAMIC,
        system->physicsSystem, NULL, NULL, system->tempAllocator);
}

void getCharacterPosition(const PhysicsSystem *system, const Character *character, vec3 out) {
    (void) system;
    JPH_RVec3 p;
    JPH_CharacterVirtual_GetPosition(character->handle, &p);
    out[0] = p.x;
    out[1] = p.y;
    out[2] = p.z;
}

bool characterOnGround(const PhysicsSystem *system, const Character *character) {
    (void) system;
    return JPH_CharacterBase_GetGroundState((JPH_CharacterBase *) character->handle)
           == JPH_GroundState_OnGround;
}
