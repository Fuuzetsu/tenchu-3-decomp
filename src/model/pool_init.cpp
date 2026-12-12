#include "model_pool.h"

extern "C" void *memset(void *out, int value, unsigned size);

ModelPool modelPool;

ModelPool::ModelPool()
{
    memset(this, 0, sizeof(*this));
}

ModelPool::~ModelPool()
{
}

ModelAttachment::ModelAttachment()
{
    memset(this, 0, sizeof(*this));
}

ModelAttachment::~ModelAttachment()
{
}

Model::Model()
{
    memset(this, 0, sizeof(*this));
}

Model::~Model()
{
    releaseAttachments();
}
