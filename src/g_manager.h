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
#include "r_material.h"
#include "r_mesh.h"
#include "r_texture.h"

#include "uthash.h"

typedef struct {
    uint64_t key;
    size_t cpuResourceIndex;
    size_t gpuResourceIndex;    /* multiple later, 1 to 1 now */
    size_t materialIndex;

    UT_hash_handle hh;
} Entry;

/*
 * At present, CPU resources don't need to be frequently unloaded and reloaded,
 * so the table below is used as the Hash Entry's value.
 */
typedef struct {
    CPUMesh **cpuMesh;
    size_t cpuMeshCount;
    size_t cpuMeshCapacity;

    CPUTexture **cpuTexture;
    size_t cpuTextureCount;
    size_t cpuTextureCapacity;

    GPUMesh **gpuMesh;
    size_t gpuMeshCount;
    size_t gpuMeshCapacity;

    GPUTexture **gpuTexture;
    size_t gpuTextureCount;
    size_t gpuTextureCapacity;

    Material **material;
    size_t materialCount;
    size_t materialCapacity;

    Entry *meshHash;
    Entry *textureHash;
    Entry *materialHash;
} ResourceManager;

Result initResourceManager(ResourceManager *manager);
void   releaseResourceManager(ResourceManager *manager);

const CPUMesh *getCPUMesh(const ResourceManager *manager, uint64_t key);
const CPUTexture *getCPUTexture(const ResourceManager *manager, uint64_t key);
const GPUMesh *getGPUMesh(const ResourceManager *manager, uint64_t key);
const GPUTexture *getGPUTexture(const ResourceManager *manager, uint64_t key);
const Material *getMaterial(const ResourceManager *manager, uint64_t key);

uint64_t addCPUMesh(ResourceManager *manager, CPUMesh *mesh);
uint64_t addCPUTexture(ResourceManager *manager, CPUTexture *texture);
uint64_t addMaterial(ResourceManager *manager, Material *material);
Result   addGPUMesh(ResourceManager *manager, uint64_t cpuKey, GPUMesh *mesh);
Result   addGPUTexture(ResourceManager *manager, uint64_t cpuKey, GPUTexture *texture);

#endif //QUAD_G_MANAGER_H
