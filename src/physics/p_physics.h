/* 
 * p_physics.h
 *
 * Copyright (c) 2027 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 01/01/2027
 */

#ifndef QUAD_P_PHYSICS_H
#define QUAD_P_PHYSICS_H

#include "cglm/cglm.h"

#define MAX_BODIES        (65536 + 16)
#define MAX_BODY_PAIRS    262144
#define MAX_CONTACTS      262144

typedef enum {
    RIGID_BODY_TYPE_STATIC,
    RIGID_BODY_TYPE_DYNAMIC,
} RigidBodyType;

typedef struct PhysicsSystem PhysicsSystem;

typedef struct RigidBody {
    uint64_t id;
} RigidBody;

PhysicsSystem *initPhysicsSystem();

void destroyPhysicsSystem(PhysicsSystem *system);

typedef struct RigidBodyOptions {
    RigidBodyType type;
    vec3 halfExtents;
    vec3 position;
    versor rotation;
    float friction;
    float restitution;
} RigidBodyOptions;

RigidBody createBoxWithOptions(PhysicsSystem *system, RigidBodyOptions options);

#define createBox(system, ...) \
    createBoxWithOptions(system, (RigidBodyOptions){__VA_ARGS__})

void stepPhysicsSystem(const PhysicsSystem *physicsSystem, float deltaTime);

void getPositionAndRotation(const PhysicsSystem *system, RigidBody body, vec3 *position, versor *rotation);

typedef struct Character Character;

Character *createCharacter(PhysicsSystem *system, float height, float radius, vec3 position);

void destroyCharacter(PhysicsSystem *system, Character *character);

void setCharacterVelocity(const PhysicsSystem *system, Character *character, vec3 velocity);

void updateCharacter(const PhysicsSystem *system, Character *character, float deltaTime);

void getCharacterPosition(const PhysicsSystem *system, const Character *character, vec3 out);

bool characterOnGround(const PhysicsSystem *system, const Character *character);

#endif //QUAD_P_PHYSICS_H
