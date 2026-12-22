/* 
 * g_manager.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/20/2026
 */

#ifndef QUAD_G_MANAGER_H
#define QUAD_G_MANAGER_H

#include "re_key.h"
#include "re_mesh.h"
#include "re_texture.h"
#include "re_material.h"
#include "render/r_material.h"
#include "render/r_shader.h"

#include "uthash.h"

/* ER
 * CPU Mesh    1 : 1    GPU Mesh
 * CPU Texture 1 : N    GPU Texture
 * Material    N : N    GPU Texture
 *
 * Entity      N : 0..1 GPU Mesh
 * Entity      N : 0..1 Material
 * Entity      N : 0..1 Shader
 * Entity      1 : 1    TRS
 * Entity      1 : 0..1 Collider
 * Entity      N : 1    Entity (Only 1 parent)
 */


/* TODO: Implement find 1 cpu texture to multiple gpu texture */
/* Resource Entry */
typedef struct { CPUMeshKey key;    uint64_t index; UT_hash_handle hh; } CPUMeshEntry;
typedef struct { CPUTextureKey key; uint64_t index; UT_hash_handle hh; GPUTextureKey defaultGPUKey; } CPUTextureEntry;
typedef struct { CPUMeshKey key;    uint64_t index; UT_hash_handle hh; } GPUMeshEntry;
typedef struct { GPUTextureKey key; uint64_t index; UT_hash_handle hh; } GPUTextureEntry;
typedef struct { MaterialKey key;   uint64_t index; UT_hash_handle hh; } MaterialEntry;
typedef struct { ShaderKey key;     uint64_t index; UT_hash_handle hh; } ShaderEntry;

/*
 * At present, CPU resources don't need to be frequently unloaded and reloaded,
 * so the table below is used as the Hash Entry's value.
 */
typedef struct ResourceManager_ {
    CPUMesh *cpuMesh;
    size_t cpuMeshCount;
    size_t cpuMeshCapacity;

    CPUTexture *cpuTexture;
    size_t cpuTextureCount;
    size_t cpuTextureCapacity;

    GPUMesh *gpuMesh;
    size_t gpuMeshCount;
    size_t gpuMeshCapacity;

    GPUTexture *gpuTexture;
    size_t gpuTextureCount;
    size_t gpuTextureCapacity;

    CPUMaterial *material;
    size_t materialCount;
    size_t materialCapacity;

    Shader *shader;
    size_t shaderCount;
    size_t shaderCapacity;

    GPUTextureKey defaultWhiteTexture;
    GPUTextureKey defaultNormalTexture;

    CPUMeshEntry    *cpuMeshHash;
    CPUTextureEntry *cpuTextureHash;
    GPUMeshEntry    *gpuMeshHash;
    GPUTextureEntry *gpuTextureHash;
    MaterialEntry   *materialHash;
    ShaderEntry     *shaderHash;
} ResourceManager;

Result initResourceManager(ResourceManager *manager);
void   releaseResourceManager(ResourceManager *manager);

const CPUMesh       *getCPUMesh     (const ResourceManager *manager, CPUMeshKey key);
const CPUTexture    *getCPUTexture  (const ResourceManager *manager, CPUTextureKey key);
const GPUMesh       *getGPUMesh     (const ResourceManager *manager, GPUMeshKey key);
const GPUTexture    *getGPUTexture  (const ResourceManager *manager, GPUTextureKey key);
const CPUMaterial   *getMaterial    (const ResourceManager *manager, MaterialKey key);
const Shader        *getShader      (const ResourceManager *manager, ShaderKey key);

/* Resolve a resource-layer material into a renderer-layer material view. */
Result resolveGPUMaterial(const ResourceManager *manager, MaterialKey key,
                          GPUMaterial *out);
Result resolveCPUTexture(const ResourceManager *manager, CPUTextureKey key,
                         const GPUTexture **out);

Result addCPUMesh(ResourceManager *manager, const CPUMesh *mesh, CPUMeshKey *key);
Result addCPUTexture(ResourceManager *manager, const CPUTexture *texture, CPUTextureKey *key);
Result bindGPUMesh(ResourceManager *manager, const GPUMesh *mesh, CPUMeshKey cpu, GPUMeshKey *key);
Result bindGPUTexture(ResourceManager *manager, const GPUTexture *texture, CPUTextureKey cpu, GPUTextureKey *key);
Result addMaterial(ResourceManager *manager, const CPUMaterial *material, MaterialKey *key);
Result addShader(ResourceManager *manager, const Shader *shader, ShaderKey *key);

#endif //QUAD_G_MANAGER_H
