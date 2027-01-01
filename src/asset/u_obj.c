/* 
 * u_obj.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */
// #define TOBJ_ENABLE_FILE_IO
#include "tiny_obj_c.h"
#include "u_obj.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static int scene_to_mesh(const tobj_scene_f *scene, CPUMesh *mesh) {
    memset(mesh, 0, sizeof(*mesh));

    size_t total_indices = 0;
    for (size_t s = 0; s < scene->num_shapes; s++) {
        total_indices += scene->shapes[s].mesh.num_indices;
    }
    if (total_indices == 0) {
        return 0;
    }

    size_t cap = 16;
    while (cap < total_indices * 2) cap <<= 1;
    size_t mask = cap - 1;

    typedef struct {
        int vi;
        int ti;
        int ni;
        unsigned int out;
    } dedup_entry;

    dedup_entry *tab = (dedup_entry *) calloc(cap, sizeof(dedup_entry));
    if (!tab) return -1;
    for (size_t i = 0; i < cap; i++) tab[i].vi = -1;

    size_t out_vc = 0;

    unsigned int *tmp_indices = (unsigned int *) malloc(total_indices * sizeof(unsigned int));
    if (!tmp_indices) {
        free(tab);
        return -1;
    }

    size_t idx_pos = 0;

    for (size_t s = 0; s < scene->num_shapes; s++) {
        const tobj_mesh_f *tm = &scene->shapes[s].mesh;
        for (size_t i = 0; i < tm->num_indices; i++) {
            tobj_index idx = tm->indices[i];
            int vi = idx.vertex_index;
            int ti = idx.texcoord_index;
            int ni = idx.normal_index;

            size_t slot = ((size_t) vi * 1315423911u ^
                           (size_t) (ti + 1) * 2654435761u ^
                           (size_t) (ni + 1) * 2246822519u) & mask;

            while (tab[slot].vi != -1) {
                if (tab[slot].vi == vi && tab[slot].ti == ti && tab[slot].ni == ni) break;
                slot = (slot + 1) & mask;
            }

            if (tab[slot].vi == -1) {
                tab[slot].vi = vi;
                tab[slot].ti = ti;
                tab[slot].out = (unsigned int) out_vc;
                out_vc++;
            }
            tmp_indices[idx_pos++] = tab[slot].out;
        }
    }

    free(tab);

    mesh->vc = out_vc;
    mesh->positions = (float *) malloc(out_vc * 3 * sizeof(float));
    if (!mesh->positions) {
        free(tmp_indices);
        return -1;
    }

    int has_uv = (scene->attrib.texcoords.count > 0);
    int has_col = (scene->attrib.colors.count > 0);
    int has_norm = (scene->attrib.normals.count > 0);

    if (has_uv) {
        mesh->uvs = (float *) malloc(out_vc * 2 * sizeof(float));
        if (!mesh->uvs) {
            free(mesh->positions);
            free(tmp_indices);
            return -1;
        }
    }
    if (has_col) {
        mesh->colors = (float *) malloc(out_vc * 4 * sizeof(float));
        if (!mesh->colors) {
            free(mesh->uvs);
            free(mesh->positions);
            free(tmp_indices);
            return -1;
        }
    }
    if (has_norm) {
        mesh->normals = (float *) malloc(out_vc * 3 * sizeof(float));
        if (!mesh->normals) {
            free(mesh->colors);
            free(mesh->uvs);
            free(mesh->positions);
            free(tmp_indices);
            return -1;
        }
    }

    tab = (dedup_entry *) calloc(cap, sizeof(dedup_entry));
    if (!tab) {
        free(mesh->normals);
        free(mesh->colors);
        free(mesh->uvs);
        free(mesh->positions);
        free(tmp_indices);
        return -1;
    }
    for (size_t i = 0; i < cap; i++) tab[i].vi = -1;

    size_t next_out = 0;
    for (size_t s = 0; s < scene->num_shapes; s++) {
        const tobj_mesh_f *tm = &scene->shapes[s].mesh;
        for (size_t i = 0; i < tm->num_indices; i++) {
            tobj_index idx = tm->indices[i];
            int vi = idx.vertex_index;
            int ti = idx.texcoord_index;
            int ni = idx.normal_index;

            size_t slot = ((size_t) vi * 1315423911u ^
                           (size_t) (ti + 1) * 2654435761u ^
                           (size_t) (ni + 1) * 2246822519u) & mask;

            while (tab[slot].vi != -1) {
                if (tab[slot].vi == vi && tab[slot].ti == ti && tab[slot].ni == ni) break;
                slot = (slot + 1) & mask;
            }

            if (tab[slot].vi == -1) {
                tab[slot].vi = vi;
                tab[slot].ti = ti;
                tab[slot].out = (unsigned int) next_out;

                const float *vp = scene->attrib.vertices.ptr + (size_t) vi * 3;
                mesh->positions[next_out * 3 + 0] = vp[0];
                mesh->positions[next_out * 3 + 1] = vp[1];
                mesh->positions[next_out * 3 + 2] = vp[2];

                if (has_uv && ti >= 0) {
                    const float *tp = scene->attrib.texcoords.ptr + (size_t) ti * 2;
                    mesh->uvs[next_out * 2 + 0] = tp[0];
                    mesh->uvs[next_out * 2 + 1] = tp[1];
                } else if (has_uv) {
                    mesh->uvs[next_out * 2 + 0] = 0.0f;
                    mesh->uvs[next_out * 2 + 1] = 0.0f;
                }

                if (has_col) {
                    if ((size_t) vi * 3 + 2 < scene->attrib.colors.count) {
                        const float *cp = scene->attrib.colors.ptr + (size_t) vi * 3;
                        mesh->colors[next_out * 4 + 0] = cp[0];
                        mesh->colors[next_out * 4 + 1] = cp[1];
                        mesh->colors[next_out * 4 + 2] = cp[2];
                    } else {
                        mesh->colors[next_out * 4 + 0] = 1.0f;
                        mesh->colors[next_out * 4 + 1] = 1.0f;
                        mesh->colors[next_out * 4 + 2] = 1.0f;
                    }
                }

                if (has_norm && ni >= 0) {
                    const float *np = scene->attrib.normals.ptr + (size_t) ni * 3;
                    mesh->normals[next_out * 3 + 0] = np[0];
                    mesh->normals[next_out * 3 + 1] = np[1];
                    mesh->normals[next_out * 3 + 2] = np[2];
                } else {
                    mesh->normals[next_out * 3 + 0] = 0.0f;
                    mesh->normals[next_out * 3 + 1] = 0.0f;
                    mesh->normals[next_out * 3 + 2] = 1.0f;
                }

                next_out++;
            }
        }
    }

    free(tab);

    mesh->ic = total_indices;
    mesh->indices = tmp_indices;

    return 0;
}

int loadObjMesh(const char *path, CPUMesh *out, char *errbuf, size_t errbuf_size) {
    if (!path || !out) {
        if (errbuf && errbuf_size) snprintf(errbuf, errbuf_size, "invalid argument");
        return -1;
    }

    tobj_scene_f scene;
    tobj_load_config cfg = tobj_default_config();
    cfg.triangulate = true;
    cfg.store_vertex_colors = true;

    tobj_diag diag = {0};

    tobj_result r = tobj_load_obj_from_file_f(&scene, path, &cfg, &diag);
    if (r != TOBJ_OK) {
        if (errbuf && errbuf_size) {
            if (diag.err && diag.err_len > 0) {
                size_t n = diag.err_len < errbuf_size - 1 ? diag.err_len : errbuf_size - 1;
                memcpy(errbuf, diag.err, n);
                errbuf[n] = '\0';
            } else {
                snprintf(errbuf, errbuf_size, "tinyobj_c load failed: %s",
                    tobj_result_string(r));
            }
        }
        tobj_diag_free(&diag, NULL);
        return -1;
    }

    int conv = scene_to_mesh(&scene, out);
    tobj_scene_free_f(&scene);
    tobj_diag_free(&diag, NULL);

    if (conv != 0) {
        if (errbuf && errbuf_size) snprintf(errbuf, errbuf_size, "mesh conversion failed");
        return -1;
    }
    return 0;
}


Result loadObjMesh_(const char *path, CPUMesh *out) {

}