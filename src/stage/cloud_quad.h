#pragma once

#define CLOUD_CORNERS() \
    fog[0].x = cloud->position[i].x - cloud->size[i] - center.x; \
    fog[1].x = cloud->position[i].x - cloud->size[i] - center.x; \
    fog[2].x = cloud->position[i].x + cloud->size[i] - center.x; \
    fog[3].x = cloud->position[i].x + cloud->size[i] - center.x; \
    fog[0].y = -cloud->position[i].y - cloud->size[i] - center.y; \
    fog[1].y = -cloud->position[i].y + cloud->size[i] - center.y; \
    fog[2].y = -cloud->position[i].y - cloud->size[i] - center.y; \
    fog[3].y = -cloud->position[i].y + cloud->size[i] - center.y; \
    fog[0].z = cloud->position[i].z - center.z; \
    fog[1].z = cloud->position[i].z - center.z; \
    fog[2].z = cloud->position[i].z - center.z; \
    fog[3].z = cloud->position[i].z - center.z

#define APPEND_CLOUD(rgb) \
    fog[0].u = fog[2].u = (cloud->tile[i] * 32.0f + 0.5f) / 256; \
    fog[1].u = fog[3].u = fog[0].u + 31.0f / 256; \
    fog[0].color = fog[1].color = fog[2].color = fog[3].color = \
        (unsigned(cloud->alpha[i]) << 24) | (rgb); \
    APPEND_WORLD_VERTEX(fog[0]); \
    APPEND_WORLD_VERTEX(fog[1]); \
    APPEND_WORLD_VERTEX(fog[3]); \
    APPEND_WORLD_VERTEX(fog[2])
