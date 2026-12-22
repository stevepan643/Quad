/*
 * material_types.h
 *
 * Shared material semantics used by both CPUMaterial and GPUMaterial.
 */

#ifndef QUAD_MATERIAL_TYPES_H
#define QUAD_MATERIAL_TYPES_H

typedef enum {
    ALPHA_MODE_OPAQUE = 0,
    ALPHA_MODE_MASK,
    ALPHA_MODE_BLEND
} AlphaMode;

#endif /* QUAD_MATERIAL_TYPES_H */
