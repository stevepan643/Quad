/*
 * game_test.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 *
 * This file is part of Quad.
 * Created at 12/29/2026
 */
#include "game/g_game.h"
#include "render/r_mesh.h"
#include "render/r_shader.h"
#include "render/r_material.h"
#include "resource/re_manager.h"
#include "resource/re_mesh.h"
#include "resource/re_texture.h"
#include "resource/re_material.h"
#include "asset/u_obj.h"
#include "game/g_player.h"
#include "layer/l_layer.h"
#include "layer/l_stack.h"
#include "physics/p_physics.h"

#define FIXED_DT    (1.0f / 60.0f)
#define GRAVITY     9.8f
#define JUMP_SPEED  5.0f
#define MOVE_SPEED  7.5f

typedef struct {
    vec3 position;
    vec3 scale;
} LevelBlock;

LevelBlock k_levelBlocks[] = {
    { { 0.000f, -1.743f, -44.171f }, { 12.259f, 0.217f, 46.306f } },  // Cube
    { { 0.000f, -0.778f, -3.014f }, { 2.984f, 0.176f, 1.000f } },  // Cube.001
    { { 0.000f, 0.149f, -9.042f }, { 2.984f, 0.176f, 1.000f } },  // Cube.002
    { { 0.000f, 2.183f, -21.059f }, { 2.984f, 0.176f, 1.000f } },  // Cube.003
    { { 0.000f, 1.198f, -15.000f }, { 2.984f, 0.176f, 1.000f } },  // Cube.004
    { { -2.544f, 2.183f, -28.458f }, { 0.094f, 0.176f, 2.455f } },  // Cube.005
    { { 0.000f, 2.183f, -35.137f }, { 2.984f, 0.176f, 0.296f } },  // Cube.006
    { { 0.000f, 2.183f, -41.023f }, { 2.984f, 0.176f, 1.000f } },  // Cube.007
    { { -2.373f, 2.183f, -46.985f }, { 1.062f, 0.176f, 1.000f } },  // Cube.008
    { { 2.772f, 3.154f, -53.009f }, { 1.062f, 0.176f, 1.000f } },  // Cube.009
    { { 2.772f, 5.167f, -65.083f }, { 1.062f, 0.176f, 1.000f } },  // Cube.010
    { { -2.373f, 4.230f, -59.059f }, { 1.062f, 0.176f, 1.000f } },  // Cube.011
    { { 3.851f, 4.309f, -71.189f }, { 0.754f, 1.690f, 0.754f } },  // Cube.012
    { { 2.255f, 5.313f, -74.803f }, { 0.754f, 1.690f, 0.754f } },  // Cube.013
    { { -1.991f, 7.311f, -81.756f }, { 0.754f, 1.690f, 0.754f } },  // Cube.014
    { { -0.396f, 6.307f, -78.142f }, { 0.754f, 1.690f, 0.754f } },  // Cube.015
    { { -1.142f, 9.310f, -88.842f }, { 0.754f, 1.690f, 0.754f } },  // Cube.018
    { { -4.003f, 8.306f, -85.228f }, { 0.754f, 1.690f, 0.754f } },  // Cube.019
    { { 4.498f, 11.670f, -87.260f }, { 1.383f, 0.176f, 1.000f } },  // Cube.016
    { { 2.073f, 13.771f, -72.966f }, { 1.062f, 0.176f, 1.000f } },  // Cube.017
    { { 2.772f, 14.794f, -68.003f }, { 1.062f, 0.176f, 1.000f } },  // Cube.020
    { { 2.772f, 12.811f, -78.076f }, { 1.062f, 0.176f, 1.000f } },  // Cube.021
    { { 4.272f, 11.811f, -82.952f }, { 1.062f, 0.176f, 1.000f } },  // Cube.022
};

typedef struct {
    GPUMeshKey mesh;
    MaterialKey material;
    mat4 model;
} SceneObject;

typedef struct {
    mat4 view;
    mat4 projection;
    vec3 cameraPos;
} FrameUniforms;

static vec3 k_lightPosition = { 0.0f, 30.0f, -44.171f };

typedef struct {
    Player player;
    Character *playerCharacter;
    PhysicsSystem *physics;

    float physicsAccumulator;
    vec3 prevPlayerPosition;

    ShaderKey shader;
    ShaderKey sightShader;
    ShaderKey lightShader;

    SceneObject *objects;
    size_t objectCount;

    SceneObject sight;
    SceneObject light;

    Game *game;
} Scene;

static Result prepareTexture(ResourceManager *rm, const char *path,
                             TextureOptions options,
                             CPUTextureKey *outKey) {
    CPUTexture cpu = {0};
    Result r = loadCPUTexture(path, &cpu);
    if (r != RESULT_OK) return r;

    CPUTextureKey cpuTextureKey = CPUTextureKeyNone;
    r = addCPUTexture(rm, &cpu, &cpuTextureKey);
    if (r != RESULT_OK) {
        releaseCPUTexture(&cpu);
        return r;
    }

    const CPUTexture *owned = getCPUTexture(rm, cpuTextureKey);
    if (owned == NULL) {
        releaseCPUTexture(&cpu);
        return RESULT_ERR_INVALID_ARG;
    }

    GPUTexture gpu = {0};
    r = loadGPUTexture(owned, &gpu, options);
    if (r != RESULT_OK) {
        releaseCPUTexture(&cpu);
        return r;
    }

    GPUTextureKey gpuTextureKey = GPUTextureKeyNone;
    r = bindGPUTexture(rm, &gpu, cpuTextureKey, &gpuTextureKey);
    if (r != RESULT_OK) {
        releaseGPUTexture(&gpu);
        releaseCPUTexture(&cpu);
        return r;
    }

    releaseCPUTexture(&cpu);

    *outKey = cpuTextureKey;
    return RESULT_OK;
}

static Result prepareMesh(ResourceManager *rm, CPUMesh *cpu, GPUMeshKey *outKey) {

    CPUMeshKey cpuMeshKey = CPUMeshKeyNone;
    Result r = addCPUMesh(rm, cpu, &cpuMeshKey);
    if (r != RESULT_OK) {
        releaseCPUMesh(cpu);
        return r;
    }

    const CPUMesh *owned = getCPUMesh(rm, cpuMeshKey);
    if (owned == NULL) {
        releaseCPUMesh(cpu);
        return RESULT_ERR_INVALID_ARG;
    }

    GPUMesh gpu = {0};
    r = loadGPUMesh(owned, &gpu);
    if (r != RESULT_OK) {
        releaseCPUMesh(cpu);
        return r;
    }

    GPUMeshKey gpuMeshKey = GPUMeshKeyNone;
    r = bindGPUMesh(rm, &gpu, cpuMeshKey, &gpuMeshKey);
    if (r != RESULT_OK) {
        releaseGPUMesh(&gpu);
        releaseCPUMesh(cpu);
        return r;
    }

    releaseCPUMesh(cpu);

    *outKey = gpuMeshKey;
    return RESULT_OK;
}

static void makeSightMesh(CPUMesh *m) {
    m->vc = 4;
    m->ic = 6;

    m->positions = malloc(sizeof(float) * 4 * 3);
    m->uvs = malloc(sizeof(float) * 4 * 2);
    m->indices = malloc(sizeof(unsigned int) * 6);

    if (!m->positions || !m->uvs || !m->indices) {
        releaseCPUMesh(m);
    }

    const float h = 0.5f;

    const float vertices[] = {
        -h, -h, 0.f,
         h, -h, 0.f,
         h,  h, 0.f,
        -h,  h, 0.f
    };

    const float uvs[] = {
        0.f, 0.f,
        1.f, 0.f,
        1.f, 1.f,
        0.f, 1.f
    };

    const unsigned int indices[] = {
        0, 1, 2,
        0, 2, 3
    };

    memcpy(m->positions, vertices, sizeof(vertices));
    memcpy(m->uvs, uvs, sizeof(uvs));
    memcpy(m->indices, indices, sizeof(indices));
}

static void initScene(Scene *scene, ResourceManager *rm) {
    Shader shader = newShader("resources/shaders/shader.vert",
                              "resources/shaders/shader.frag");
    Shader sightShader = newShader("resources/shaders/sight.vert",
                                   "resources/shaders/sight.frag");
    ShaderKey shaderKey = ShaderKeyNone;
    if (addShader(rm, &shader, &shaderKey) != RESULT_OK) {
        deleteShader(&shader);
        printf("Failed to load shader");
        return;
    }
    scene->shader = shaderKey;
    if (addShader(rm, &sightShader, &shaderKey) != RESULT_OK) {
        deleteShader(&sightShader);
        printf("Failed to load sight shader");
        return;
    }
    scene->sightShader = shaderKey;

    Shader lightShader = newShader("resources/shaders/light.vert",
                                   "resources/shaders/light.frag");
    ShaderKey lightShaderKey = ShaderKeyNone;
    if (addShader(rm, &lightShader, &lightShaderKey) != RESULT_OK) {
        deleteShader(&lightShader);
        printf("Failed to load light shader");
        return;
    }
    scene->lightShader = lightShaderKey;

    /* ---------- Textures ---------- */

    CPUTextureKey planeKey = CPUTextureKeyNone;
    CPUTextureKey cubeTexKey = CPUTextureKeyNone;
    CPUTextureKey cubeSpecKey = CPUTextureKeyNone;
    CPUTextureKey sightTexKey = CPUTextureKeyNone;

    if (prepareTexture(rm, "resources/textures/plane3.jpg",
                       (TextureOptions){
                           .minFilter = GL_LINEAR_MIPMAP_LINEAR,
                           .magFilter = GL_LINEAR,
                           .wrapS     = GL_REPEAT,
                           .wrapT     = GL_REPEAT,
                           .generateMipmap = true
                       }, &planeKey) != RESULT_OK)
        printf("Failed to load plane3.jpg");

    if (prepareTexture(rm, "resources/textures/container2.png",
                       (TextureOptions){
                           .minFilter = GL_LINEAR_MIPMAP_LINEAR,
                           .magFilter = GL_LINEAR,
                           .wrapS     = GL_REPEAT,
                           .wrapT     = GL_REPEAT,
                           .generateMipmap = true
                       }, &cubeTexKey) != RESULT_OK)
        printf("Failed to load container2.png");

    if (prepareTexture(rm, "resources/textures/container2_specular.png",
                       (TextureOptions){
                           .minFilter = GL_LINEAR_MIPMAP_LINEAR,
                           .magFilter = GL_LINEAR,
                           .wrapS     = GL_REPEAT,
                           .wrapT     = GL_REPEAT,
                           .generateMipmap = true
                       }, &cubeSpecKey) != RESULT_OK)
        printf("Failed to load container2_specular.png");

    if (prepareTexture(rm, "resources/textures/sight.png",
                       (TextureOptions){
                           .minFilter = GL_NEAREST,
                           .magFilter = GL_NEAREST,
                           .wrapS     = GL_CLAMP_TO_EDGE,
                           .wrapT     = GL_CLAMP_TO_EDGE,
                           .generateMipmap = false
                       }, &sightTexKey) != RESULT_OK)
        printf("Failed to load sight.png");

    /* ---------- Materials (CPU descriptors, only keys in Scene) ---------- */

    CPUMaterial planeMat = newCPUMaterial();
    planeMat.albedoMap = planeKey;
    MaterialKey planeMatKey = MaterialKeyNone;
    if (addMaterial(rm, &planeMat, &planeMatKey) != RESULT_OK)
        printf("Failed to add plane material");

    CPUMaterial cubeMat = newCPUMaterial();
    cubeMat.albedoMap = cubeTexKey;
    cubeMat.specularMap = cubeSpecKey;
    MaterialKey cubeMatKey = MaterialKeyNone;
    if (addMaterial(rm, &cubeMat, &cubeMatKey) != RESULT_OK)
        printf("Failed to add cube material");

    CPUMaterial sightMat = newCPUMaterial();
    sightMat.albedoMap = sightTexKey;
    sightMat.baseColor[0] = 1.0f;
    sightMat.baseColor[1] = 1.0f;
    sightMat.baseColor[2] = 0.3f;
    MaterialKey sightMatKey = MaterialKeyNone;
    if (addMaterial(rm, &sightMat, &sightMatKey) != RESULT_OK)
        printf("Failed to add sight material");

    CPUMaterial lightMat = newCPUMaterial();
    lightMat.baseColor[0] = 1.0f;
    lightMat.baseColor[1] = 1.0f;
    lightMat.baseColor[2] = 1.0f;
    MaterialKey lightMatKey = MaterialKeyNone;
    if (addMaterial(rm, &lightMat, &lightMatKey) != RESULT_OK)
        printf("Failed to add light material");

    /* ---------- Meshes ---------- */

    GPUMeshKey sightMeshKey = GPUMeshKeyNone;

    CPUMesh sightCPUMesh = {0};
    makeSightMesh(&sightCPUMesh);
    if (prepareMesh(rm, &sightCPUMesh, &sightMeshKey) != RESULT_OK)
        printf("Failed to upload sight mesh");

    GPUMeshKey cubeMeshKey = GPUMeshKeyNone;

    CPUMesh cubeCPUMesh = {0};
    if (loadObjMesh("resources/models/cube.obj", &cubeCPUMesh, NULL, 0) == 0) {
        if (prepareMesh(rm, &cubeCPUMesh, &cubeMeshKey) != RESULT_OK)
            printf("Failed to upload cube mesh");
    } else {
        printf("Failed to load cube.obj");
    }

    /* ---------- Visible light source (unlit white cube) ---------- */

    scene->light.mesh     = cubeMeshKey;
    scene->light.material = lightMatKey;

    glm_mat4_identity(scene->light.model);
    glm_translate(scene->light.model, k_lightPosition);
    glm_scale(scene->light.model, (vec3){ 0.8f, 0.8f, 0.8f });

    /* ---------- Scene objects: only MeshKey / MaterialKey + transform ---------- */

    scene->objectCount = sizeof(k_levelBlocks) / sizeof(k_levelBlocks[0]);
    scene->objects = malloc(sizeof(*scene->objects) * scene->objectCount);

    if (scene->objects != NULL) {
        for (size_t i = 0; i < scene->objectCount; i++) {
            scene->objects[i].mesh     = cubeMeshKey;
            scene->objects[i].material = cubeMatKey;

            glm_mat4_identity(scene->objects[i].model);
            glm_translate(scene->objects[i].model, k_levelBlocks[i].position);
            glm_scale(scene->objects[i].model, k_levelBlocks[i].scale);
        }

        scene->objects[0].material = planeMatKey;
    } else {
        printf("Failed to allocate scene objects");
        scene->objectCount = 0;
    }

    /* ---------- Sight ---------- */

    scene->sight.mesh     = sightMeshKey;
    scene->sight.material = sightMatKey;

    glm_mat4_identity(scene->sight.model);
    glm_translate(scene->sight.model, (vec3){ 320.f, 240.f, 0.f });
    glm_scale(scene->sight.model, (vec3){ 32.f, 32.f, 1.f });

    /* ---------- Player / checkpoint ---------- */

    scene->player = (Player){
        .position   = { 0.f, 3.f, 0.f },
        .velocity   = { 0.f, 0.f, 0.f },
        .onGround   = false,
        .halfHeight = 1.5f
    };

    /* ---------- Physics world ---------- */

    scene->physics = initPhysicsSystem();
    if (!scene->physics) {
        printf("Failed to init physics\n");
        return;
    }

    for (size_t i = 0; i < sizeof(k_levelBlocks) / sizeof(k_levelBlocks[0]); ++i) {
        createBox(scene->physics,
            .type = RIGID_BODY_TYPE_STATIC,
            .halfExtents = { k_levelBlocks[i].scale[0],
                             k_levelBlocks[i].scale[1],
                             k_levelBlocks[i].scale[2] },
            .position = { k_levelBlocks[i].position[0],
                          k_levelBlocks[i].position[1],
                          k_levelBlocks[i].position[2] });
    }

    createBox(scene->physics,
        .type = RIGID_BODY_TYPE_STATIC,
        .halfExtents = { 0.8f, 0.8f, 0.8f },
        .position = { k_lightPosition[0], k_lightPosition[1], k_lightPosition[2] });

    scene->playerCharacter = createCharacter(scene->physics,
                                             scene->player.halfHeight * 2.0f, 0.4f,
                                             scene->player.position);
    if (!scene->playerCharacter)
        printf("Failed to create player character\n");

    scene->physicsAccumulator = 0.0f;
    glm_vec3_copy(scene->player.position, scene->prevPlayerPosition);
}

static void freeScene(const Scene *scene) {
    free(scene->objects);
}

static void drawSceneObject(Game *game,
                            ShaderKey shaderKey,
                            const SceneObject *object,
                            const FrameUniforms *uniforms) {
    if (object->mesh.key == 0 || object->material.key == 0) return;

    const GPUMesh *mesh = getGPUMesh(&game->manager, object->mesh);
    if (mesh == NULL) return;

    const Shader *shader = getShader(&game->manager, shaderKey);
    if (shader == NULL) return;

    GPUMaterial material;
    if (resolveGPUMaterial(&game->manager, object->material, &material) != RESULT_OK)
        return;

    useShader(shader);
    glUniformMatrix4fv(shader->u_view, 1, GL_FALSE, &uniforms->view[0][0]);
    glUniformMatrix4fv(shader->u_projection, 1, GL_FALSE, &uniforms->projection[0][0]);
    glUniformMatrix4fv(shader->u_model, 1, GL_FALSE, &object->model[0][0]);

    if (shader->u_cameraPos != -1)
        glUniform3fv(shader->u_cameraPos, 1, uniforms->cameraPos);

    GLint lightPosLoc = glGetUniformLocation(shader->id, "u_lightPos");
    if (lightPosLoc != -1)
        glUniform3fv(lightPosLoc, 1, k_lightPosition);

    if (shader->u_normalMatrix != (GLuint)-1) {
        mat3 upper, normalMatrix;
        for (int c = 0; c < 3; c++)
            for (int r = 0; r < 3; r++)
                upper[c][r] = object->model[c][r];

        glm_mat3_inv(upper, normalMatrix);
        glm_mat3_transpose(normalMatrix);

        glUniformMatrix3fv(shader->u_normalMatrix, 1, GL_FALSE, &normalMatrix[0][0]);
    }

    useMaterial(shader, &material);
    drawMesh(mesh);
}

static void drawSight(Game *game, Scene *scene, const float width, const float height) {
    FrameUniforms frame;
    glm_mat4_identity(frame.view);
    glm_ortho(0.f, width, height, 0.f, -1.f, 1.f, frame.projection);

    glm_mat4_identity(scene->sight.model);
    glm_translate(scene->sight.model,
                  (vec3){ width * 0.5f, height * 0.5f, 0.f });
    glm_scale(scene->sight.model,
              (vec3){ 32.f, 32.f, 1.f });

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);

    drawSceneObject(game, scene->sightShader, &scene->sight, &frame);

    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
}

static void inLoop(Game *game, float dt, float time, void *user) {
    (void)game; (void)time;
    LayerStack *stack = user;
    updateLayerStack(stack, dt);
    drawLayerStack(stack);
}

static void cameraUpdate(Layer *self, float delta) {
    (void)delta;
    Scene *scene = self->user;
    Game *game = scene->game;
    Player *p = &scene->player;

    float t = scene->physicsAccumulator / FIXED_DT;
    if (t < 0.f) t = 0.f;
    if (t > 1.f) t = 1.f;

    vec3 cameraPos;
    glm_vec3_lerp(scene->prevPlayerPosition, p->position, t, cameraPos);
    setCameraPosition(&game->camera, cameraPos);
}

static void renderDraw(Layer *self) {
    Scene *scene = self->user;
    Game *game = scene->game;

    FrameUniforms frame;
    getViewMatrix(&game->camera, &frame.view);
    getProjectionMatrix(&game->camera, &frame.projection);
    glm_vec3_copy(game->camera.position, frame.cameraPos);

    for (size_t i = 0; i < scene->objectCount; i++) {
        drawSceneObject(game, scene->shader, &scene->objects[i], &frame);
    }
    drawSceneObject(game, scene->lightShader, &scene->light, &frame);
    drawSight(game, scene, (float)game->width, (float)game->height);
}

static void playerUpdate(Layer *self, float delta) {
    Scene *scene = self->user;
    Game *game = scene->game;
    Player *p = &scene->player;
    Character *ch = scene->playerCharacter;

    if (!scene->physics || !ch) return;

    vec3 forward = { cosf(game->camera.yaw), 0.f, sinf(game->camera.yaw) };
    glm_vec3_normalize(forward);
    vec3 right;
    glm_vec3_cross(forward, (vec3){0.f, 1.f, 0.f}, right);
    glm_vec3_normalize(right);

    vec3 wish = {0.f, 0.f, 0.f};
    if (game->cursor.hidden) {
        if (game->input.keys[QUAD_KEY_W].held) glm_vec3_add(wish, forward, wish);
        if (game->input.keys[QUAD_KEY_S].held) glm_vec3_sub(wish, forward, wish);
        if (game->input.keys[QUAD_KEY_D].held) glm_vec3_add(wish, right, wish);
        if (game->input.keys[QUAD_KEY_A].held) glm_vec3_sub(wish, right, wish);
    }

    float wl = glm_vec3_norm(wish);
    if (wl > 0.f) glm_vec3_scale(wish, 1.f / wl, wish);

    const float k = 8.f;
    float alpha = 1.f - expf(-k * delta);

    vec3 targetVel;
    glm_vec3_scale(wish, MOVE_SPEED, targetVel);

    vec3 horizVel = { p->velocity[0], 0.f, p->velocity[2] };
    glm_vec3_lerp(horizVel, targetVel, alpha, horizVel);
    p->velocity[0] = horizVel[0];
    p->velocity[2] = horizVel[2];

    static bool jumpPending = false;
    if (game->cursor.hidden && game->input.keys[QUAD_KEY_SPACE].pressed)
        jumpPending = true;

    scene->physicsAccumulator += delta;

    int steps = 0;
    while (scene->physicsAccumulator >= FIXED_DT && steps < 8) {
        bool grounded = characterOnGround(scene->physics, ch);

        if (grounded && p->velocity[1] < 0.f) p->velocity[1] = 0.f;

        p->velocity[1] -= GRAVITY * FIXED_DT;

        if (jumpPending) {
            if (grounded) p->velocity[1] = JUMP_SPEED;
            jumpPending = false;
        }

        vec3 before;
        glm_vec3_copy(p->position, before);

        setCharacterVelocity(scene->physics, ch, p->velocity);
        updateCharacter(scene->physics, ch, FIXED_DT);
        stepPhysicsSystem(scene->physics, FIXED_DT);

        getCharacterPosition(scene->physics, ch, p->position);
        glm_vec3_copy(before, scene->prevPlayerPosition);

        scene->physicsAccumulator -= FIXED_DT;
        ++steps;
    }
    if (steps == 8)
        scene->physicsAccumulator = 0.0f;

    p->onGround = characterOnGround(scene->physics, ch);
}

static Result cursorJoin(Layer *self) {
    Game *game = self->user;

    cursorSetTracking(&game->cursor, true);
    cursorSetHidden(&game->cursor, true);
    return RESULT_OK;
}

static void cursorUpdate(Layer *self, float delta) {
    Game *game = self->user;
    (void)delta;

    if (game->input.keys[QUAD_KEY_ESC].pressed) {
        bool enable = !game->cursor.tracking;
        cursorSetTracking(&game->cursor, enable);
        cursorSetHidden(&game->cursor, enable);
    }

    if (!game->cursor.tracking) return;

    game->camera.yaw   += game->input.mouseDelta[0] * 0.002f;
    game->camera.pitch += game->input.mouseDelta[1] * 0.002f;

    if (game->camera.pitch >  1.55f) game->camera.pitch =  1.55f;
    if (game->camera.pitch < -1.55f) game->camera.pitch = -1.55f;
}

int main(void) {
    Game game = {0};
    Scene scene = {0};
    LayerStack stack = {0};

    initGame(&game);
    initScene(&scene, &game.manager);
    initLayerStack(&stack);

    scene.game = &game;
    Layer layers[] = {
        {
            .name = "cursor",
            .ops = { .join = cursorJoin, .update = cursorUpdate },
            .user = &game,
        },
        {
            .name = "player",
            .ops = { .update = playerUpdate },
            .user = &scene,
        },
        {
            .name = "camera",
            .ops = { .update = cameraUpdate },
            .user = &scene,
        },
        {
            .name = "render",
            .ops = { .draw = renderDraw },
            .user = &scene,
        },
    };

    for (size_t i = 0; i < sizeof(layers) / sizeof(layers[0]); i++) {
        addLayer(&stack, &layers[i]);
    }

    runGame(&game, inLoop, &stack);

    destroyCharacter(scene.physics, scene.playerCharacter);
    destroyPhysicsSystem(scene.physics);
    destroyLayerStack(&stack);
    freeScene(&scene);

    endGame(&game);
    return 0;
}
