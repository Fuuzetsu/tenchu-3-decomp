#include "model_draw.h"
#include "linkage.h"

DATA_SECTION ModelDrawNode drawHead = {};
DATA_SECTION ModelDrawNode drawTail = {};
DATA_SECTION ModelDrawNode layerMarkers[DrawLayers] = {};
DATA_SECTION ModelDrawNode layerEnds[DrawLayers] = {};
DATA_SECTION Vec4 layerVectors[DrawLayers] = {};
DATA_SECTION int modelDrawRequests = 0;
DATA_SECTION int skippedModels = 0;
DATA_SECTION short lastModelId = 0;

void initModelDrawList()
{
    int i;
    drawHead.sortKey = 0;
    drawHead.drawType = 0;
    drawHead.next = 0;
    drawHead.previous = &drawTail;
    drawTail.sortKey = 0xffffffff;
    drawTail.drawType = 0;
    drawTail.next = &drawHead;
    drawTail.previous = (ModelDrawNode *)-1;
    for (i = 0; i < DrawLayers; ++i) {
        layerMarkers[i].sortKey = (unsigned)i << 28;
        layerMarkers[i].drawType = 5;
        layerMarkers[i].drawMode = i;
        layerEnds[i].sortKey = 10;
        layerEnds[i].drawType = 0;
        layerEnds[i].drawMode = i;
        insertModelMarker(&layerMarkers[i]);
        insertModelMarker(&layerEnds[i]);
    }
    for (i = 0; i < DrawLayers; ++i)
        layerVectors[i].w = 1.0f;
    modelDrawRequests = 0;
    skippedModels = 0;
    lastModelId = -1;
}

void queueModelNode(ModelDrawNode *node)
{
    int drawLayer = node->sortKey >> 28;
    ModelDrawNode *marker;
    if (drawLayer > 7)
        return;
    if (node->drawType == 2)
        marker = &layerMarkers[drawLayer + 1];
    else
        marker = &layerMarkers[drawLayer];
    insertModelNode(node, marker);
}

void insertModelNode(ModelDrawNode *node, ModelDrawNode *at)
{
    ModelDrawNode *first;
    int inserted = 0;
    if (node->drawType & InDrawList)
        return;
    if (node->drawType == 2) {
        first = at->next;
        node->previous = at;
        node->next = first;
        at->next = node;
        first->previous = node;
        node->drawType |= InDrawList;
        inserted = 1;
        return;
    }
    do {
        if (at->sortKey > node->sortKey) {
            first = at->next;
            node->previous = at;
            node->next = first;
            at->next = node;
            first->previous = node;
            node->drawType |= InDrawList;
            inserted = 1;
            break;
        }
        at = at->previous;
    } while (at != (ModelDrawNode *)-1);
}

void insertModelMarker(ModelDrawNode *node)
{
    ModelDrawNode *first;
    ModelDrawNode *where = &drawHead;
    int inserted = 0;
    // The empty marker test preserves VC7.1 register selection at the loop entry.
    if (node->drawType & InDrawList) {}
    do {
        if (where->sortKey > node->sortKey) {
            first = where->next;
            node->previous = where;
            node->next = first;
            where->next = node;
            first->previous = node;
            node->drawType |= InDrawList;
            inserted = 1;
            break;
        }
        where = where->previous;
    } while (where != (ModelDrawNode *)-1);
}

int submitModelNode(ModelDrawNode *node, int mode)
{
    ++modelDrawRequests;
    node->drawMode = mode & 0xffff;
    node->sortKey = (mode & 0x7000) << 16;
    queueModelNode(node);
    return 1;
}
