/* 
 * g_manager.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/20/2026
 */

#include "g_manager.h"

#define INITIAL_CAPACITY 8

static uint64_t g_nextKey = 0;

static uint64_t newKey(void) {
    uint64_t k = ++g_nextKey;
    if (k == 0) {
        k = ++g_nextKey;
    }
    return k;
}

static Result growArray(void **data, size_t *capacity, size_t elementSize) {
    size_t newCapacity = *capacity == 0 ? INITIAL_CAPACITY : *capacity * 2;
    if (newCapacity < *capacity || newCapacity > SIZE_MAX / elementSize)
        return RESULT_ERR_ARRAY_GROW;

    void *newData = realloc(*data, newCapacity * elementSize);
    if (newData == NULL) return RESULT_ERR_MEM_REALLOC;

    *data = newData;
    *capacity = newCapacity;
    return RESULT_OK;
}

Result initResourceManager(ResourceManager *manager) {
    if (manager == NULL) return RESULT_ERR_NULL_POINTER;

    memset(manager, 0, sizeof(*manager));

    manager->cpuMeshCapacity = INITIAL_CAPACITY;
    manager->cpuTextureCapacity = INITIAL_CAPACITY;
    manager->gpuMeshCapacity = INITIAL_CAPACITY;
    manager->gpuTextureCapacity = INITIAL_CAPACITY;
    manager->materialCapacity = INITIAL_CAPACITY;

    manager->cpuMesh    = malloc(sizeof(CPUMesh *)    * manager->cpuMeshCapacity);
    manager->cpuTexture = malloc(sizeof(CPUTexture *) * manager->cpuTextureCapacity);
    manager->gpuMesh    = malloc(sizeof(GPUMesh *)    * manager->gpuMeshCapacity);
    manager->gpuTexture = malloc(sizeof(GPUTexture *) * manager->gpuTextureCapacity);
    manager->material   = malloc(sizeof(Material *)   * manager->materialCapacity);

    if (manager->cpuMesh == NULL || manager->cpuTexture == NULL ||
        manager->gpuMesh == NULL || manager->gpuTexture == NULL ||
        manager->material == NULL) {
        free(manager->cpuMesh);
        free(manager->cpuTexture);
        free(manager->gpuMesh);
        free(manager->gpuTexture);
        free(manager->material);
        memset(manager, 0, sizeof(*manager));
        return RESULT_ERR_MEM_ALLOC;
        }

    return RESULT_OK;
}
void releaseResourceManager(ResourceManager *manager) {
    if (manager == NULL) return;

    for (size_t i = 0; i < manager->cpuMeshCount; i++) {
        releaseCPUMesh(manager->cpuMesh[i]);
        free(manager->cpuMesh[i]);
    }
    for (size_t i = 0; i < manager->cpuTextureCount; i++) {
        releaseCPUTexture(manager->cpuTexture[i]);
        free(manager->cpuTexture[i]);
    }
    for (size_t i = 0; i < manager->gpuMeshCount; i++) {
        releaseGPUMesh(manager->gpuMesh[i]);
        free(manager->gpuMesh[i]);
    }
    for (size_t i = 0; i < manager->gpuTextureCount; i++) {
        releaseGPUTexture(manager->gpuTexture[i]);
        free(manager->gpuTexture[i]);
    }
    for (size_t i = 0; i < manager->materialCount; i++) {
        free(manager->material[i]);
    }

    Entry *entry, *tmp;
    HASH_ITER(hh, manager->meshHash, entry, tmp) {
        HASH_DEL(manager->meshHash, entry);
        free(entry);
    }
    HASH_ITER(hh, manager->textureHash, entry, tmp) {
        HASH_DEL(manager->textureHash, entry);
        free(entry);
    }
    HASH_ITER(hh, manager->materialHash, entry, tmp) {
        HASH_DEL(manager->materialHash, entry);
        free(entry);
    }

    free(manager->cpuMesh);
    free(manager->cpuTexture);
    free(manager->gpuMesh);
    free(manager->gpuTexture);
    free(manager->material);
    memset(manager, 0, sizeof(*manager));
}

const CPUMesh *getCPUMesh(const ResourceManager *manager, uint64_t key) {
    if (manager == NULL || key == 0) return NULL;
    Entry *entry = NULL;
    HASH_FIND(hh, manager->meshHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->cpuResourceIndex >= manager->cpuMeshCount) return NULL;
    return manager->cpuMesh[entry->cpuResourceIndex];
}

const CPUTexture *getCPUTexture(const ResourceManager *manager, uint64_t key) {
    if (manager == NULL || key == 0) return NULL;
    Entry *entry = NULL;
    HASH_FIND(hh, manager->textureHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->cpuResourceIndex >= manager->cpuTextureCount) return NULL;
    return manager->cpuTexture[entry->cpuResourceIndex];
}

const GPUMesh *getGPUMesh(const ResourceManager *manager, uint64_t key) {
    if (manager == NULL || key == 0) return NULL;
    Entry *entry = NULL;
    HASH_FIND(hh, manager->meshHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->gpuResourceIndex >= manager->gpuMeshCount) return NULL;
    return manager->gpuMesh[entry->gpuResourceIndex];
}

const GPUTexture *getGPUTexture(const ResourceManager *manager, uint64_t key) {
    if (manager == NULL || key == 0) return NULL;
    Entry *entry = NULL;
    HASH_FIND(hh, manager->textureHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->gpuResourceIndex >= manager->gpuTextureCount) return NULL;
    return manager->gpuTexture[entry->gpuResourceIndex];
}

const Material *getMaterial(const ResourceManager *manager, uint64_t key) {
    if (manager == NULL || key == 0) return NULL;
    Entry *entry = NULL;
    HASH_FIND(hh, manager->materialHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->materialIndex >= manager->materialCount) return NULL;
    return manager->material[entry->materialIndex];
}

uint64_t addCPUMesh(ResourceManager *manager, CPUMesh *mesh) {
    if (manager == NULL || mesh == NULL) return 0;

    if (manager->cpuMeshCount >= manager->cpuMeshCapacity) {
        if (growArray((void **)&manager->cpuMesh,
                      &manager->cpuMeshCapacity, sizeof(CPUMesh *)) != RESULT_OK)
            return 0;
    }

    CPUMesh *slot = malloc(sizeof(*slot));
    if (slot == NULL) return 0;

    Entry *entry = malloc(sizeof(*entry));
    if (entry == NULL) { free(slot); return 0; }

    entry->key = newKey();
    entry->cpuResourceIndex = manager->cpuMeshCount;
    entry->gpuResourceIndex = SIZE_MAX;
    entry->materialIndex = SIZE_MAX;

    *slot = *mesh;
    *mesh = (CPUMesh){0};

    manager->cpuMesh[entry->cpuResourceIndex] = slot;
    manager->cpuMeshCount++;

    HASH_ADD(hh, manager->meshHash, key, sizeof(entry->key), entry);
    return entry->key;
}

uint64_t addCPUTexture(ResourceManager *manager, CPUTexture *texture) {
    if (manager == NULL || texture == NULL) return 0;

    if (manager->cpuTextureCount >= manager->cpuTextureCapacity) {
        if (growArray((void **)&manager->cpuTexture,
                      &manager->cpuTextureCapacity, sizeof(CPUTexture *)) != RESULT_OK)
            return 0;
    }

    CPUTexture *slot = malloc(sizeof(*slot));
    if (slot == NULL) return 0;

    Entry *entry = malloc(sizeof(*entry));
    if (entry == NULL) { free(slot); return 0; }

    entry->key = newKey();
    entry->cpuResourceIndex = manager->cpuTextureCount;
    entry->gpuResourceIndex = SIZE_MAX;
    entry->materialIndex = SIZE_MAX;

    *slot = *texture;
    *texture = (CPUTexture){0};

    manager->cpuTexture[entry->cpuResourceIndex] = slot;
    manager->cpuTextureCount++;

    HASH_ADD(hh, manager->textureHash, key, sizeof(entry->key), entry);
    return entry->key;
}

uint64_t addMaterial(ResourceManager *manager, Material *material) {
    if (manager == NULL || material == NULL) return 0;

    if (manager->materialCount >= manager->materialCapacity) {
        if (growArray((void **)&manager->material,
                      &manager->materialCapacity, sizeof(Material *)) != RESULT_OK)
            return 0;
    }

    Material *slot = malloc(sizeof(*slot));
    if (slot == NULL) return 0;

    Entry *entry = malloc(sizeof(*entry));
    if (entry == NULL) { free(slot); return 0; }

    entry->key = newKey();
    entry->cpuResourceIndex = SIZE_MAX;
    entry->gpuResourceIndex = SIZE_MAX;
    entry->materialIndex = manager->materialCount;

    *slot = *material;
    *material = (Material){0};

    manager->material[entry->materialIndex] = slot;
    manager->materialCount++;

    HASH_ADD(hh, manager->materialHash, key, sizeof(entry->key), entry);
    return entry->key;
}

Result addGPUMesh(ResourceManager *manager, uint64_t cpuKey, GPUMesh *mesh) {
    if (manager == NULL || mesh == NULL || cpuKey == 0) return RESULT_ERR_INVALID_ARG;

    Entry *entry = NULL;
    HASH_FIND(hh, manager->meshHash, &cpuKey, sizeof(cpuKey), entry);
    if (entry == NULL) return RESULT_ERR_INVALID_ARG;
    if (entry->gpuResourceIndex != SIZE_MAX) return RESULT_ERR_INVALID_ARG;

    if (manager->gpuMeshCount >= manager->gpuMeshCapacity) {
        Result r = growArray((void **)&manager->gpuMesh,
                             &manager->gpuMeshCapacity, sizeof(GPUMesh *));
        if (r != RESULT_OK) return r;
    }

    GPUMesh *slot = malloc(sizeof(*slot));
    if (slot == NULL) return RESULT_ERR_MEM_ALLOC;

    *slot = *mesh;
    *mesh = (GPUMesh){0};

    entry->gpuResourceIndex = manager->gpuMeshCount;
    manager->gpuMesh[entry->gpuResourceIndex] = slot;
    manager->gpuMeshCount++;
    return RESULT_OK;
}

Result addGPUTexture(ResourceManager *manager, uint64_t cpuKey, GPUTexture *texture) {
    if (manager == NULL || texture == NULL || cpuKey == 0) return RESULT_ERR_INVALID_ARG;

    Entry *entry = NULL;
    HASH_FIND(hh, manager->textureHash, &cpuKey, sizeof(cpuKey), entry);
    if (entry == NULL) return RESULT_ERR_INVALID_ARG;
    if (entry->gpuResourceIndex != SIZE_MAX) return RESULT_ERR_INVALID_ARG;

    if (manager->gpuTextureCount >= manager->gpuTextureCapacity) {
        Result r = growArray((void **)&manager->gpuTexture,
                             &manager->gpuTextureCapacity, sizeof(GPUTexture *));
        if (r != RESULT_OK) return r;
    }

    GPUTexture *slot = malloc(sizeof(*slot));
    if (slot == NULL) return RESULT_ERR_MEM_ALLOC;

    *slot = *texture;
    *texture = (GPUTexture){0};

    entry->gpuResourceIndex = manager->gpuTextureCount;
    manager->gpuTexture[entry->gpuResourceIndex] = slot;
    manager->gpuTextureCount++;
    return RESULT_OK;
}