        switch (s.body->spawnMode) {
        case 0:
            s.body->displacement.y = itemRebound(s.body->velocity.y);
            // Fall through. The initial bounce is overwritten even for an aimed throw.
        case 8:
        case 9:
            s.body->displacement.y = 1.0f;
            break;
        default:
            s.body->displacement.y = -2.0f;
        }
        s.body->displacement.w = 0.0f;
