#include "model_pool.h"

extern "C" int rand();

void clearActiveAttachments()
{
    activeCloth[0].owner = 0;
    activeCloth[1].owner = 0;
}

void Model::setCloth(int enabled)
{
    int i;
    for (i = 0; i < 2; ++i) {
        if (activeCloth[i].owner == this) {
            clothEnabled = enabled;
            if (!enabled)
                activeCloth[i].owner = 0;
            return;
        }
    }
    for (i = 0; i < 2; ++i) {
        if (!activeCloth[i].owner) {
            clothEnabled = enabled;
            if (enabled)
                activeCloth[i].owner = this;
            activeCloth[i].damping = (float)(rand() % 100) / 1000.0f + 0.6f;
            activeCloth[i].gravity = (float)(rand() % 1000) / 1000.0f + 0.5f;
            return;
        }
    }
}

void ModelAttachment::init(void *graphicsDevice)
{
    device = graphicsDevice;
    damping = 0.5f;
    gravity = 0.5f;
    unknown321c = 0.5f;
    buildLinks();
}

void ModelAttachment::makeGrid(int cols, int lines, float dx, float dy)
{
    int row, j;
    grid = 1;
    vertexCount = cols * lines;
    for (row = 0; row < lines; ++row) {
        for (j = 0; j < cols; ++j) {
            mesh[row * cols + j].x = j * dx;
            mesh[row * cols + j].y = row * (0.0f - dy);
            mesh[row * cols + j].z = 0.0f;
            mesh[row * cols + j].color = 0xffffffff;
            mesh[row * cols + j].u = (float)j / (cols - 1);
            mesh[row * cols + j].v = (float)row / (lines - 1);
        }
    }
    indexCount = makeClothIndices(indices, lines, cols);
    columns = cols;
    rows = lines;
    widthStep = dx;
    heightStep = dy;
    vertices[0].pinned = 1;
    vertices[cols - 1].pinned = 1;
    for (row = 0; row < vertexCount; ++row) {
        if (vertices[row].pinned) {
            vertices[row].velocityOrPin.x = mesh[row].x;
            vertices[row].velocityOrPin.y = mesh[row].y;
            vertices[row].velocityOrPin.z = mesh[row].z;
        }
    }
}

int makeClothIndices(unsigned short *out, int rows, int columns)
{
    int i, base, indices = 0, j;
    for (i = 0; i < rows - 1; ++i) {
        for (j = 0; j < columns - 1; ++j) {
            base = i * columns + j;
            out[indices] = base;
            out[indices + 1] = base + 1;
            out[indices + 2] = base + columns;
            out[indices + 3] = base + columns;
            out[indices + 4] = base + 1;
            out[indices + 5] = base + columns + 1;
            indices += 6;
        }
    }
    return indices;
}

void ModelAttachment::buildLinks()
{
    int current, neighbor, which, ids[9], face, edgeIndex;
    float edgeLength[9];
    for (current = 0; current < vertexCount; ++current) {
        for (neighbor = 0; neighbor < 6; ++neighbor)
            vertices[current].neighbors[neighbor] = 0xffff;
        for (neighbor = 0; neighbor < 9; ++neighbor)
            ids[neighbor] = -1;

        // Collect distinct neighbors from the triangles touching this point.
        for (edgeIndex = 0; edgeIndex < indexCount; ++edgeIndex) {
            if (current == indices[edgeIndex]) {
                which = edgeIndex - edgeIndex % 3;
                for (face = 0; face < 3; ++face) {
                    if (which == edgeIndex) {
                        ++which;
                        continue;
                    }
                    for (neighbor = 0; neighbor < 9; ++neighbor) {
                        if (ids[neighbor] == indices[which])
                            break;
                        if (ids[neighbor] == -1) {
                            ApiVector3 delta;
                            ids[neighbor] = indices[which];
                            delta.x = mesh[indices[which]].x - mesh[current].x;
                            delta.y = mesh[indices[which]].y - mesh[current].y;
                            delta.z = mesh[indices[which]].z - mesh[current].z;
                            edgeLength[neighbor] = apiLength3(&delta);
                            break;
                        }
                    }
                    ++which;
                }
            }
        }

        // The simulation stores at most six links in increasing distance order.
        for (edgeIndex = 0; edgeIndex < 6; ++edgeIndex) {
            float shortest = 10000.0f;
            which = -1;
            for (neighbor = 0; neighbor < 9; ++neighbor) {
                if (ids[neighbor] != -1 && shortest > edgeLength[neighbor]) {
                    shortest = edgeLength[neighbor];
                    which = neighbor;
                }
            }
            if (which != -1) {
                vertices[current].restLength[edgeIndex] = shortest;
                vertices[current].neighbors[edgeIndex] = ids[which];
                ids[which] = -1;
            }
        }
        if (vertices[current].pinned)
            ++pinCount;
    }
}
