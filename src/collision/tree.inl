    copyVector(&w->nodeMin, &collisionMin);
    copyVector(&w->nodeMax, &collisionMax);
    w->node = collisionRoot;
    collisionDepth = 0;
    while (1) {
        copyVector(&w->leftMin, &w->nodeMin);
        copyVector(&w->leftMax, &w->nodeMax);
        copyVector(&w->rightMin, &w->nodeMin);
        copyVector(&w->rightMax, &w->nodeMax);
        int plane = w->node->flags & AxisMask;
        switch (plane) {
        case SplitZ:
            w->rightMin.z = w->node->plane;
            w->leftMax.z = w->rightMin.z;
            break;
        case SplitY:
            w->rightMin.y = w->node->plane;
            w->leftMax.y = w->rightMin.y;
            break;
        case SplitX:
            w->rightMin.x = w->node->plane;
            w->leftMax.x = w->rightMin.x;
        }

        // Test leaves immediately. Save an internal left branch while
        // descending into the right branch.
        if (leftInBounds()) {
            if (w->node->flags & LeftIsLeaf) {
                w->leaf = w->node->leftList;
                VISIT_LEFT();
            } else {
                copyVector(&w->minStack[collisionDepth], &w->leftMin);
                copyVector(&w->maxStack[collisionDepth], &w->leftMax);
                w->stack[collisionDepth] = w->node->left;
                ++collisionDepth;
            }
        }
        if (rightInBounds()) {
            if (w->node->flags & RightIsLeaf) {
                w->leaf = w->node->rightList;
                VISIT_RIGHT();
            } else {
                copyVector(&w->nodeMin, &w->rightMin);
                copyVector(&w->nodeMax, &w->rightMax);
                w->node = w->node->right;
                continue;
            }
        }
        if (collisionDepth) {
            --collisionDepth;
            copyVector(&w->nodeMin, &w->minStack[collisionDepth]);
            copyVector(&w->nodeMax, &w->maxStack[collisionDepth]);
            w->node = w->stack[collisionDepth];
        } else {
            break;
        }
    }
