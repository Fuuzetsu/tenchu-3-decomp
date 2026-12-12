#include "model_pool.h"

void ModelAttachment::step()
{
    for (int i = 0; i < vertexCount; ++i) {
        if (vertices[i].pinned)
            continue;
        vertices[i].velocityOrPin.y -= gravity;
        vertices[i].velocityOrPin -= movement;
        vertices[i].velocityOrPin *= damping;
    }
    applyTension();
    integrate();
    if (grid)
        constrainGrid();
    movement *= 0.0f;
    updateNormals();
}

void ModelAttachment::integrate()
{
    for (int i = 0; i < vertexCount; ++i) {
        vertices[i].visited = 0;
        if (vertices[i].pinned)
            continue;
        mesh[i].x += vertices[i].velocityOrPin.x;
        mesh[i].y += vertices[i].velocityOrPin.y;
        mesh[i].z += vertices[i].velocityOrPin.z;
        if (mesh[i].y < floorY + 1.0f)
            mesh[i].y = floorY + 1.0f;
    }
}

void ModelAttachment::applyTension()
{
    float extra, distance;
    ApiVector3 ab;
    int root, end, slot;
    pinCount = 0;
    for (root = 0; root < vertexCount; ++root) {
        if (vertices[root].pinned)
            ++pinCount;
        if (vertices[root].visited)
            break;
        for (slot = 0; slot < 6; ++slot) {
            end = vertices[root].neighbors[slot];
            if (end == 0xffff)
                continue;
            if (vertices[end].visited)
                continue;
            ab.x = mesh[end].x - mesh[root].x;
            ab.y = mesh[end].y - mesh[root].y;
            ab.z = mesh[end].z - mesh[root].z;
            distance = apiLength3(&ab);
            if (distance <= vertices[root].restLength[slot])
                continue;
            extra = distance - vertices[root].restLength[slot];
            ab /= distance;
            ab *= extra;
            if (!vertices[end].pinned)
                vertices[end].velocityOrPin -= ab * 0.5f;
            if (!vertices[root].pinned)
                vertices[root].velocityOrPin += ab * 0.5f;
        }
        vertices[root].visited = 1;
    }
}

void ModelAttachment::constrainGrid()
{
    float extra, distance;
    ApiVector3 ab;
    int root, end;
    pinCount = 0;
    for (root = 0; root < vertexCount; ++root)
        if (vertices[root].pinned)
            ++pinCount;
    for (root = 0; root < vertexCount; ++root) {
        if (!vertices[root].pinned)
            continue;
        for (end = 0; end < vertexCount; ++end) {
            if (vertices[end].pinned)
                continue;
            ab.x = mesh[end].x - mesh[root].x;
            ab.y = mesh[end].y - mesh[root].y;
            ab.z = mesh[end].z - mesh[root].z;
            distance = apiLength3(&ab);
            ApiVector3 pin, freePos;
            if (!softPins && root % columns != end % columns)
                continue;
            pin.x = (root % columns) * widthStep;
            pin.y = (root / columns) * heightStep;
            pin.z = 0.0f;
            freePos.x = (end % columns) * widthStep;
            freePos.y = (end / columns) * heightStep;
            freePos.z = 0.0f;
            pin = freePos - pin;
            extra = apiLength3(&pin);
            if (distance <= extra)
                continue;
            extra = distance - extra;
            ab /= distance;
            ab *= extra;
            if (softPins) {
                ab *= 0.5f / pinCount;
                vertices[end].velocityOrPin -= ab;
            } else {
                mesh[end].x -= ab.x;
                mesh[end].y -= ab.y;
                mesh[end].z -= ab.z;
            }
        }
    }
}

#define ACCUMULATE_FACE(a, b) \
    edge1.x = mesh[a].x - mesh[i].x; \
    edge1.y = mesh[a].y - mesh[i].y; \
    edge1.z = mesh[a].z - mesh[i].z; \
    second.x = mesh[b].x - mesh[i].x; \
    second.y = mesh[b].y - mesh[i].y; \
    second.z = mesh[b].z - mesh[i].z; \
    apiCross3(&edge1, &second, &edge1); \
    normal += edge1

void ModelAttachment::updateNormals()
{
    for (int i = 0; i < vertexCount; ++i) {
        ApiVector3 edge1, second, normal;
        normal.x = normal.y = normal.z = 0.0f;
        int number = 0;
        if (!grid) {
            for (int current = 0; current < 6; ++current) {
                int index1, index2;
                index2 = current + 1;
                if (index2 >= 6)
                    index2 = 0;
                index1 = vertices[i].neighbors[current];
                index2 = vertices[i].neighbors[index2];
                if (index1 == 0xffff || index2 == 0xffff)
                    continue;
                ACCUMULATE_FACE(index1, index2);
            }
        } else {
            if (i - columns > 0 && (i + 1) % columns != 0) {
                ACCUMULATE_FACE(i - columns, i + 1);
            }
            if (i + columns < vertexCount && (i + 1) % columns != 0) {
                ACCUMULATE_FACE(i + 1, i + columns);
            }
            // Retail uses a signed remainder. At i == 0 the left neighbor
            // can be mesh[-1]. Keep this boundary behavior for the Xbox build.
            if (i + columns < vertexCount && (i - 1) % columns != columns - 1) {
                ACCUMULATE_FACE(i + columns, i - 1);
            }
            if ((i - 1) % columns != columns - 1 && i - columns > 0) {
                ACCUMULATE_FACE(i - 1, i - columns);
            }
        }
        apiNormalize3(&normal, &normal);
        vertices[i].normal = normal;
    }
}
