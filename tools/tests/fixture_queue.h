#pragma once

#include "file_queue.h"

// Fixtures that supply their own file operations never create a worker.
inline FileQueue::FileQueue() = default;
inline FileQueue::~FileQueue() = default;
