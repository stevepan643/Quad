/*
 * g_manager.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 *
 * This file is part of Quad.
 */

#include "resource/re_manager.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 8

/*
 * Resource keys are monotonically increasing and never reused.
 * 0 is reserved for "invalid".
 */
static uint64_t g_nextKey = 0;

static uint64_t newKey(void) {
    uint64_t k = ++g_nextKey;
    if (k == 0) {
        k = ++g_nextKey;
    }
    return k;
}

static Result growArray(void **data, size_t *capacity, size_t elementSize) {
    if (data == NULL || capacity == NULL || elementSize == 0)
        return RESULT_ERR_INVALID_ARG;

    size_t newCapacity = (*capacity == 0) ? INITIAL_CAPACITY : *capacity * 2;
    if (newCapacity < *capacity || newCapacity > SIZE_MAX / elementSize)
        return RESULT_ERR_OVERFLOW;

    void *newData = realloc(*data, newCapacity * elementSize);
    if (newData == NULL) return RESULT_ERR_OUT_OF_MEMORY;

    *data = newData;
    *capacity = newCapacity;
    return RESULT_OK;
}

/* ---------- CPU resource copy helpers ---------- */

static Result copyFloats(float **dst, const float *src, size_t count) {
    *dst = NULL;

    if (src == NULL || count == 0) return RESULT_OK;
    if (count > SIZE_MAX / sizeof(float)) return RESULT_ERR_OVERFLOW;

    float *p = (float *)malloc(count * sizeof(float));
    if (p == NULL) return RESULT_ERR_OUT_OF_MEMORY;

    memcpy(p, src, count * sizeof(float));
    *dst = p;
    return RESULT_OK;
}

static Result copyIndices(uint32_t **dst, const uint32_t *src, size_t count) {
    *dst = NULL;

    if (src == NULL || count == 0) return RESULT_OK;
    if (count > SIZE_MAX / sizeof(uint32_t)) return RESULT_ERR_OVERFLOW;

    uint32_t *p = (uint32_t *)malloc(count * sizeof(uint32_t));
    if (p == NULL) return RESULT_ERR_OUT_OF_MEMORY;

    memcpy(p, src, count * sizeof(uint32_t));
    *dst = p;
    return RESULT_OK;
}

static Result copyCPUMesh(const CPUMesh *src, CPUMesh *dst) {
    memset(dst, 0, sizeof(*dst));

    if (src->vc > 0 && src->positions == NULL)
        return RESULT_ERR_INVALID_ARG;
    if (src->ic > 0 && src->indices == NULL)
        return RESULT_ERR_INVALID_ARG;
    if (src->vc > SIZE_MAX / (4u * sizeof(float)))
        return RESULT_ERR_OVERFLOW;
    if (src->ic > SIZE_MAX / sizeof(uint32_t))
        return RESULT_ERR_OVERFLOW;

    Result r;

    r = copyFloats(&dst->positions, src->positions, src->vc * 3u);
    if (r != RESULT_OK) goto fail;

    r = copyFloats(&dst->uvs, src->uvs, src->vc * 2u);
    if (r != RESULT_OK) goto fail;

    r = copyFloats(&dst->colors, src->colors, src->vc * 4u);
    if (r != RESULT_OK) goto fail;

    r = copyFloats(&dst->normals, src->normals, src->vc * 3u);
    if (r != RESULT_OK) goto fail;

    r = copyIndices(&dst->indices, src->indices, src->ic);
    if (r != RESULT_OK) goto fail;

    dst->vc = src->vc;
    dst->ic = src->ic;
    return RESULT_OK;

fail:
    releaseCPUMesh(dst);
    return r;
}

/*
 * loadCPUTexture() always requests 4 components, so the decoded data is
 * RGBA8 regardless of the original file's channel count. CPUTexture.channels
 * keeps the original metadata, but the owned buffer is always w * h * 4.
 */
static Result copyCPUTexture(const CPUTexture *src, CPUTexture *dst) {
    memset(dst, 0, sizeof(*dst));

    dst->w = src->w;
    dst->h = src->h;
    dst->channels = src->channels;

    if (src->data == NULL) return RESULT_OK;
    if (src->w <= 0 || src->h <= 0) return RESULT_ERR_INVALID_ARG;

    if ((size_t)src->w > SIZE_MAX / (size_t)src->h)
        return RESULT_ERR_OVERFLOW;

    size_t pixels = (size_t)src->w * (size_t)src->h;
    if (pixels > SIZE_MAX / 4u) return RESULT_ERR_OVERFLOW;

    size_t bytes = pixels * 4u;
    uint8_t *p = (uint8_t *)malloc(bytes);
    if (p == NULL) return RESULT_ERR_OUT_OF_MEMORY;

    memcpy(p, src->data, bytes);
    dst->data = p;
    return RESULT_OK;
}

/* ---------- Lifecycle ---------- */

Result initDefaultResources(ResourceManager *manager) {
    if (manager == NULL) return RESULT_ERR_NULL_POINTER;

    uint8_t px[4] = {255, 255, 255, 255};
    CPUTexture cpu = {
        .data = px,
        .w = 1,
        .h = 1,
        .channels = 4
    };

    CPUTextureKey cpuKey = CPUTextureKeyNone;
    Result r = addCPUTexture(manager, &cpu, &cpuKey);
    if (r != RESULT_OK) return r;

    const CPUTexture *owned = getCPUTexture(manager, cpuKey);
    if (owned == NULL) return RESULT_ERR_INVALID_ARG;

    GPUTexture gpu = {0};
    r = loadGPUTexture(owned, &gpu, (TextureOptions){
        .minFilter = GL_NEAREST,
        .magFilter = GL_NEAREST,
        .wrapS = GL_CLAMP_TO_EDGE,
        .wrapT = GL_CLAMP_TO_EDGE,
        .generateMipmap = false
    });
    if (r != RESULT_OK) return r;

    GPUTextureKey gpuKey = GPUTextureKeyNone;
    r = bindGPUTexture(manager, &gpu, cpuKey, &gpuKey);
    if (r != RESULT_OK) {
        releaseGPUTexture(&gpu);
        return r;
    }

    manager->defaultWhiteTexture = gpuKey;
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
    manager->shaderCapacity = INITIAL_CAPACITY;

    manager->cpuMesh = (CPUMesh *)calloc(manager->cpuMeshCapacity, sizeof(*manager->cpuMesh));
    manager->cpuTexture = (CPUTexture *)calloc(manager->cpuTextureCapacity, sizeof(*manager->cpuTexture));
    manager->gpuMesh = (GPUMesh *)calloc(manager->gpuMeshCapacity, sizeof(*manager->gpuMesh));
    manager->gpuTexture = (GPUTexture *)calloc(manager->gpuTextureCapacity, sizeof(*manager->gpuTexture));
    manager->material = (CPUMaterial *)calloc(manager->materialCapacity, sizeof(*manager->material));
    manager->shader = (Shader *)calloc(manager->shaderCapacity, sizeof(*manager->shader));

    if (manager->cpuMesh == NULL || manager->cpuTexture == NULL ||
        manager->gpuMesh == NULL || manager->gpuTexture == NULL ||
        manager->material == NULL) {
        free(manager->cpuMesh);
        free(manager->cpuTexture);
        free(manager->gpuMesh);
        free(manager->gpuTexture);
        free(manager->material);
        free(manager->shader);
        memset(manager, 0, sizeof(*manager));
        return RESULT_ERR_OUT_OF_MEMORY;
    }

    initDefaultResources(manager);

    return RESULT_OK;
}

void releaseResourceManager(ResourceManager *manager) {
    if (manager == NULL) return;

    for (size_t i = 0; i < manager->cpuMeshCount; i++) {
        releaseCPUMesh(&manager->cpuMesh[i]);
    }
    for (size_t i = 0; i < manager->cpuTextureCount; i++) {
        releaseCPUTexture(&manager->cpuTexture[i]);
    }
    for (size_t i = 0; i < manager->gpuMeshCount; i++) {
        releaseGPUMesh(&manager->gpuMesh[i]);
    }
    for (size_t i = 0; i < manager->gpuTextureCount; i++) {
        releaseGPUTexture(&manager->gpuTexture[i]);
    }
    for (size_t i = 0; i < manager->shaderCount; i++) {
        deleteShader(&manager->shader[i]);
    }
    /* Material currently contains only values and keys. */

    CPUMeshEntry *cpuMeshEntry, *cpuMeshTmp;
    HASH_ITER(hh, manager->cpuMeshHash, cpuMeshEntry, cpuMeshTmp) {
        HASH_DEL(manager->cpuMeshHash, cpuMeshEntry);
        free(cpuMeshEntry);
    }

    CPUTextureEntry *cpuTextureEntry, *cpuTextureTmp;
    HASH_ITER(hh, manager->cpuTextureHash, cpuTextureEntry, cpuTextureTmp) {
        HASH_DEL(manager->cpuTextureHash, cpuTextureEntry);
        free(cpuTextureEntry);
    }

    GPUMeshEntry *gpuMeshEntry, *gpuMeshTmp;
    HASH_ITER(hh, manager->gpuMeshHash, gpuMeshEntry, gpuMeshTmp) {
        HASH_DEL(manager->gpuMeshHash, gpuMeshEntry);
        free(gpuMeshEntry);
    }

    GPUTextureEntry *gpuTextureEntry, *gpuTextureTmp;
    HASH_ITER(hh, manager->gpuTextureHash, gpuTextureEntry, gpuTextureTmp) {
        HASH_DEL(manager->gpuTextureHash, gpuTextureEntry);
        free(gpuTextureEntry);
    }

    MaterialEntry *materialEntry, *materialTmp;
    HASH_ITER(hh, manager->materialHash, materialEntry, materialTmp) {
        HASH_DEL(manager->materialHash, materialEntry);
        free(materialEntry);
    }

    ShaderEntry *shaderEntry, *shaderTmp;
    HASH_ITER(hh, manager->shaderHash, shaderEntry, shaderTmp) {
        HASH_DEL(manager->shaderHash, shaderEntry);
        free(shaderEntry);
    }

    free(manager->cpuMesh);
    free(manager->cpuTexture);
    free(manager->gpuMesh);
    free(manager->gpuTexture);
    free(manager->material);
    free(manager->shader);

    memset(manager, 0, sizeof(*manager));
}

/* ---------- Lookup ---------- */

const CPUMesh *getCPUMesh(const ResourceManager *manager, CPUMeshKey key) {
    if (manager == NULL || key.key == 0) return NULL;

    CPUMeshEntry *entry = NULL;
    HASH_FIND(hh, manager->cpuMeshHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->index >= manager->cpuMeshCount) return NULL;

    return &manager->cpuMesh[entry->index];
}

const CPUTexture *getCPUTexture(const ResourceManager *manager, CPUTextureKey key) {
    if (manager == NULL || key.key == 0) return NULL;

    CPUTextureEntry *entry = NULL;
    HASH_FIND(hh, manager->cpuTextureHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->index >= manager->cpuTextureCount) return NULL;

    return &manager->cpuTexture[entry->index];
}

const GPUMesh *getGPUMesh(const ResourceManager *manager, const GPUMeshKey key) {
    if (manager == NULL || key.key == 0) return NULL;

    /*
     * GPUMeshEntry is keyed by CPUMeshKey in the current header, because
     * CPUMesh and GPUMesh are 1:1. The GPUMeshKey therefore has the same
     * numeric value as its CPU mesh key.
     */
    const CPUMeshKey cpuKey = { key.key };

    GPUMeshEntry *entry = NULL;
    HASH_FIND(hh, manager->gpuMeshHash, &cpuKey, sizeof(cpuKey), entry);
    if (entry == NULL || entry->index >= manager->gpuMeshCount) return NULL;

    return &manager->gpuMesh[entry->index];
}

const GPUTexture *getGPUTexture(const ResourceManager *manager, GPUTextureKey key) {
    if (manager == NULL || key.key == 0) return NULL;

    GPUTextureEntry *entry = NULL;
    HASH_FIND(hh, manager->gpuTextureHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->index >= manager->gpuTextureCount) return NULL;

    return &manager->gpuTexture[entry->index];
}

const CPUMaterial *getMaterial(const ResourceManager *manager, MaterialKey key) {
    if (manager == NULL || key.key == 0) return NULL;

    MaterialEntry *entry = NULL;
    HASH_FIND(hh, manager->materialHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->index >= manager->materialCount) return NULL;

    return &manager->material[entry->index];
}

const Shader *getShader(const ResourceManager *manager, const ShaderKey key) {
    if (manager == NULL || key.key == 0) return NULL;

    ShaderEntry *entry = NULL;
    HASH_FIND(hh, manager->shaderHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->index >= manager->shaderCount) return NULL;

    return &manager->shader[entry->index];
}

/* ---------- Add CPU resources ---------- */

Result addCPUMesh(ResourceManager *manager, const CPUMesh *mesh, CPUMeshKey *key) {
    if (manager == NULL || mesh == NULL || key == NULL)
        return RESULT_ERR_NULL_POINTER;

    *key = CPUMeshKeyNone;

    CPUMesh copy;
    Result r = copyCPUMesh(mesh, &copy);
    if (r != RESULT_OK) return r;

    if (manager->cpuMeshCount >= manager->cpuMeshCapacity) {
        r = growArray((void **)&manager->cpuMesh,
                      &manager->cpuMeshCapacity,
                      sizeof(*manager->cpuMesh));
        if (r != RESULT_OK) {
            releaseCPUMesh(&copy);
            return r;
        }
    }

    CPUMeshEntry *entry = (CPUMeshEntry *)calloc(1, sizeof(*entry));
    if (entry == NULL) {
        releaseCPUMesh(&copy);
        return RESULT_ERR_OUT_OF_MEMORY;
    }

    uint64_t k = newKey();
    entry->key.key = k;
    entry->index = (uint64_t)manager->cpuMeshCount;

    manager->cpuMesh[manager->cpuMeshCount] = copy;
    manager->cpuMeshCount++;

    HASH_ADD(hh, manager->cpuMeshHash, key, sizeof(entry->key), entry);

    key->key = k;
    return RESULT_OK;
}

Result addCPUTexture(ResourceManager *manager, const CPUTexture *texture, CPUTextureKey *key) {
    if (manager == NULL || texture == NULL || key == NULL)
        return RESULT_ERR_NULL_POINTER;

    *key = CPUTextureKeyNone;

    CPUTexture copy;
    Result r = copyCPUTexture(texture, &copy);
    if (r != RESULT_OK) return r;

    if (manager->cpuTextureCount >= manager->cpuTextureCapacity) {
        r = growArray((void **)&manager->cpuTexture,
                      &manager->cpuTextureCapacity,
                      sizeof(*manager->cpuTexture));
        if (r != RESULT_OK) {
            releaseCPUTexture(&copy);
            return r;
        }
    }

    CPUTextureEntry *entry = (CPUTextureEntry *)calloc(1, sizeof(*entry));
    if (entry == NULL) {
        releaseCPUTexture(&copy);
        return RESULT_ERR_OUT_OF_MEMORY;
    }

    uint64_t k = newKey();
    entry->key.key = k;
    entry->index = (uint64_t)manager->cpuTextureCount;

    manager->cpuTexture[manager->cpuTextureCount] = copy;
    manager->cpuTextureCount++;

    HASH_ADD(hh, manager->cpuTextureHash, key, sizeof(entry->key), entry);

    key->key = k;
    return RESULT_OK;
}

/* ---------- Bind GPU resources ---------- */

Result bindGPUMesh(ResourceManager *manager, const GPUMesh *mesh,
                   CPUMeshKey cpu, GPUMeshKey *key) {
    if (manager == NULL || mesh == NULL || key == NULL)
        return RESULT_ERR_NULL_POINTER;

    *key = GPUMeshKeyNone;

    if (cpu.key == 0) return RESULT_ERR_INVALID_ARG;

    CPUMeshEntry *cpuEntry = NULL;
    HASH_FIND(hh, manager->cpuMeshHash, &cpu, sizeof(cpu), cpuEntry);
    if (cpuEntry == NULL) return RESULT_ERR_INVALID_ARG;

    /* CPU Mesh : GPU Mesh is 1:1, so a second binding is an error. */
    GPUMeshEntry *existing = NULL;
    HASH_FIND(hh, manager->gpuMeshHash, &cpu, sizeof(cpu), existing);
    if (existing != NULL) return RESULT_ERR_INVALID_ARG;

    Result r;
    if (manager->gpuMeshCount >= manager->gpuMeshCapacity) {
        r = growArray((void **)&manager->gpuMesh,
                      &manager->gpuMeshCapacity,
                      sizeof(*manager->gpuMesh));
        if (r != RESULT_OK) return r;
    }

    GPUMeshEntry *entry = (GPUMeshEntry *)calloc(1, sizeof(*entry));
    if (entry == NULL) return RESULT_ERR_OUT_OF_MEMORY;

    entry->key = cpu; /* GPUMeshEntry::key is CPUMeshKey in the header. */
    entry->index = (uint64_t)manager->gpuMeshCount;

    manager->gpuMesh[manager->gpuMeshCount] = *mesh;
    manager->gpuMeshCount++;

    HASH_ADD(hh, manager->gpuMeshHash, key, sizeof(entry->key), entry);

    key->key = cpu.key;
    return RESULT_OK;
}

Result bindGPUTexture(ResourceManager *manager, const GPUTexture *texture,
                      CPUTextureKey cpu, GPUTextureKey *key) {
    if (manager == NULL || texture == NULL || key == NULL)
        return RESULT_ERR_NULL_POINTER;

    *key = GPUTextureKeyNone;

    if (cpu.key == 0) return RESULT_ERR_INVALID_ARG;

    CPUTextureEntry *cpuEntry = NULL;
    HASH_FIND(hh, manager->cpuTextureHash, &cpu, sizeof(cpu), cpuEntry);
    if (cpuEntry == NULL) return RESULT_ERR_INVALID_ARG;

    /*
     * CPUTexture : GPUTexture is 1:N. The CPU key is validated here; the
     * current GPUTextureEntry has no field to store it, so the binding itself
     * is represented only by the new GPUTextureKey.
     */
    Result r;
    if (manager->gpuTextureCount >= manager->gpuTextureCapacity) {
        r = growArray((void **)&manager->gpuTexture,
                      &manager->gpuTextureCapacity,
                      sizeof(*manager->gpuTexture));
        if (r != RESULT_OK) return r;
    }

    GPUTextureEntry *entry = (GPUTextureEntry *)calloc(1, sizeof(*entry));
    if (entry == NULL) return RESULT_ERR_OUT_OF_MEMORY;

    uint64_t k = newKey();
    entry->key.key = k;
    entry->index = (uint64_t)manager->gpuTextureCount;

    cpuEntry->defaultGPUKey.key = k;

    manager->gpuTexture[manager->gpuTextureCount] = *texture;
    manager->gpuTextureCount++;

    HASH_ADD(hh, manager->gpuTextureHash, key, sizeof(entry->key), entry);

    key->key = k;
    return RESULT_OK;
}

Result addShader(ResourceManager *manager, const Shader *shader, ShaderKey *key) {
    if (manager == NULL || shader == NULL || key == NULL)
        return RESULT_ERR_NULL_POINTER;

    *key = ShaderKeyNone;

    if (shader->id == 0) return RESULT_ERR_INVALID_ARG;

    Result r;
    if (manager->shaderCount >= manager->shaderCapacity) {
        r = growArray((void **)&manager->shader,
                      &manager->shaderCapacity,
                      sizeof(*manager->shader));
        if (r != RESULT_OK) return r;
    }

    ShaderEntry *entry = (ShaderEntry *)calloc(1, sizeof(*entry));
    if (entry == NULL) return RESULT_ERR_OUT_OF_MEMORY;

    uint64_t k = newKey();
    entry->key.key = k;
    entry->index = (uint64_t)manager->shaderCount;

    manager->shader[manager->shaderCount] = *shader;
    manager->shaderCount++;

    HASH_ADD(hh, manager->shaderHash, key, sizeof(entry->key), entry);

    key->key = k;
    return RESULT_OK;
}

/* ---------- Materials ---------- */

Result addMaterial(ResourceManager *manager, const CPUMaterial *material, MaterialKey *key) {
    if (manager == NULL || material == NULL || key == NULL)
        return RESULT_ERR_NULL_POINTER;

    *key = MaterialKeyNone;

    if (manager->materialCount >= manager->materialCapacity) {
        Result r = growArray((void **)&manager->material,
                             &manager->materialCapacity,
                             sizeof(*manager->material));
        if (r != RESULT_OK) return r;
    }

    MaterialEntry *entry = (MaterialEntry *)calloc(1, sizeof(*entry));
    if (entry == NULL) return RESULT_ERR_OUT_OF_MEMORY;

    uint64_t k = newKey();
    entry->key.key = k;
    entry->index = (uint64_t)manager->materialCount;

    manager->material[manager->materialCount] = *material;
    manager->materialCount++;

    HASH_ADD(hh, manager->materialHash, key, sizeof(entry->key), entry);

    key->key = k;
    return RESULT_OK;
}

Result resolveCPUTexture(const ResourceManager *manager, CPUTextureKey key,
                         const GPUTexture **out) {
    if (manager == NULL || out == NULL) return RESULT_ERR_NULL_POINTER;

    *out = NULL;

    if (key.key == 0) return RESULT_OK;

    CPUTextureEntry *entry = NULL;
    HASH_FIND(hh, manager->cpuTextureHash, &key, sizeof(key), entry);
    if (entry == NULL || entry->defaultGPUKey.key == 0)
        return RESULT_ERR_INVALID_ARG;

    const GPUTexture *gpu = getGPUTexture(manager, entry->defaultGPUKey);
    if (gpu == NULL) return RESULT_ERR_INVALID_ARG;

    *out = gpu;
    return RESULT_OK;
}

Result resolveGPUMaterial(const ResourceManager *manager, MaterialKey key,
                          GPUMaterial *out) {
    if (manager == NULL || out == NULL) return RESULT_ERR_NULL_POINTER;
    *out = (GPUMaterial){0};

    const CPUMaterial *material = getMaterial(manager, key);
    if (material == NULL) return RESULT_ERR_INVALID_ARG;

    memcpy(out->baseColor, material->baseColor, sizeof(out->baseColor));
    out->roughness = material->roughness;
    out->metallic = material->metallic;
    out->alpha = material->alpha;

    const GPUTexture *fallback =
        getGPUTexture(manager, manager->defaultWhiteTexture);
    if (fallback == NULL) return RESULT_ERR_INVALID_ARG;

    const GPUTexture *texture;
    Result r = resolveCPUTexture(manager, material->albedoMap, &texture);
    if (r != RESULT_OK) return r;
    out->albedoMap = texture ? texture : fallback;

    /* TODO: use (128,128,255) instead */
    r = resolveCPUTexture(manager, material->normalMap, &texture);
    if (r != RESULT_OK) return r;
    out->normalMap = texture ? texture : fallback;

    r = resolveCPUTexture(manager, material->roughnessMap, &texture);
    if (r != RESULT_OK) return r;
    out->roughnessMap = texture ? texture : fallback;

    r = resolveCPUTexture(manager, material->specularMap, &texture);
    if (r != RESULT_OK) return r;
    out->specularMap = texture ? texture : fallback;

    out->alphaMode = material->alphaMode;
    out->doubleSided = material->doubleSided;
    return RESULT_OK;
}
