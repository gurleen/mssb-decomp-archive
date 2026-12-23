#include "game/field_geometry.h"
#include "game/gameplay_tables.h"
#include "game/UnknownHomes_Game.h"
#define REP_HEADER_DATA repHeaderData_3_1CB8
#include "header_rep_data.h"
#include "game/stadium_collision.h"

// .text:0x000B7F18 size:0x58 mapped:0x806F6FAC
void VecCrossProduct(Vec* out, Vec* a, Vec* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// .text:0x000B7EF0 size:0x28 mapped:0x806F6F84
f32 vecDotProduct(VecXYZ* a, VecXYZ* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

// .text:0x000B7E44 size:0xAC mapped:0x806F6ED8
int ClassifyBallDistance(f32 dist, s16 angle) {
    int diff;
    s16 angleOffset;
    f32 offset;

    if (angle < 0x1E0 || angle > 0x620) {
        return 0;
    }
    diff = angle - 0x400;
    angleOffset = 0x200 - __abs(diff);
    offset = 0.06 * angleOffset;
    if (63.0f + offset < dist) {
        return 2;
    }
    if (55.0f + offset < dist) {
        return 1;
    }
    return 0;
}

// .text:0x000B7E10 size:0x34 mapped:0x806F6EA4
BOOL IsFoulGround(f32 x, f32 z) {
    if (z < x - 0.15f) {
        return TRUE;
    }
    return z < -x - 0.15f;
}

// .text:0x000B7DD8 size:0x38 mapped:0x806F6E6C
BOOL IsBeyondBasepaths(f32 x, f32 z) {
    if (z > x + g_BaseCoords[2].z) {
        return TRUE;
    }
    return z > -x + g_BaseCoords[2].z;
}

// .text:0x000B7D6C size:0x6C mapped:0x806F6E00
BOOL IsNearFoulLine(f32 x, f32 z) {
    if (x > 0.0f) {
        if (z > x - 3.0f && z < 3.0f + x) {
            return TRUE;
        }
    } else {
        if (z > -x - 3.0f && z < 3.0f - x) {
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x000B7CDC size:0x90 mapped:0x806F6D70
BOOL CollideVerticalAt(f32 x, f32 z) {
    VecSrcDst line;
    CollisionStruct hit;
    u8 type;

    line.src.x = x;
    line.src.y = -100.0f;
    line.src.z = z;
    line.dst.x = x;
    line.dst.y = 100.0f;
    line.dst.z = z;
    type = checkCollision(&line, &hit, 0, FALSE) & 0x7F;
    if (!(type != BALL_COLLISION_TYPE_GRASS && type != BALL_COLLISION_TYPE_DIRT &&
          type != BALL_COLLISION_TYPE_ROUGH_TERRAIN && type != BALL_COLLISION_TYPE_WATER && type != 0x32)) {
        return FALSE;
    }
    return TRUE;
}

// .text:0x000B7C2C size:0xB0 mapped:0x806F6CC0
BOOL SegmentHitsCollision(Vec* from, Vec* to) {
    VecSrcDst line;
    CollisionStruct hit;
    u8 type;

    line.src.x = from->x;
    line.src.y = -from->y;
    line.src.z = from->z;
    line.dst.x = to->x;
    line.dst.y = -to->y;
    line.dst.z = to->z;
    type = checkCollision(&line, &hit, 0, FALSE) & 0x7F;
    if (!(type != BALL_COLLISION_TYPE_WALL && type != BALL_COLLISION_TYPE_STRUCTURE &&
          type != BALL_COLLISION_TYPE_FOUL_LINE && type != BALL_COLLISION_TYPE_UNCLIMBABLE_WALL &&
          type != BALL_COLLISION_TYPE_PIT_WALL && type != BALL_COLLISION_TYPE_PIT &&
          type != BALL_COLLISION_TYPE_CHOMP_HAZARD)) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000B79AC size:0x280 mapped:0x806F6A40
f32 FieldDistanceToWall(f32 x, f32 z) {
    VecSrcDst line;
    CollisionStruct hit;
    f32 dist;
    f32 scale;

    dist = dolsqrtf2(x * x + z * z);
    if (dist == 0.0f) {
        return 100.0f;
    }
    scale = 200.0f / dist;
    line.src.x = 0.0f;
    line.src.y = -0.5f;
    line.src.z = 0.0f;
    line.dst.x = x * scale;
    line.dst.y = -0.5f;
    line.dst.z = z * scale;
    checkCollision(&line, &hit, 0, FALSE);
    return dolsqrtf2(hit.position.x * hit.position.x + hit.position.z * hit.position.z) - dist;
}
