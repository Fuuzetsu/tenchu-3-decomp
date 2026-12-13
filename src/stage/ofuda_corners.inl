    for (corner = 0; corner < 4; ++corner) {
        corners[corner].x = SHEET[corner].x;
        corners[corner].y = -SHEET[corner].y;
        corners[corner].z = SHEET[corner].z;
        center.x += SHEET[corner].x;
        center.y += -SHEET[corner].y;
        center.z += SHEET[corner].z;
    }
    center /= 4;
    center.w = 1;
    corners[0].u = 0.126f;
    corners[0].v = 0.376f;
    corners[1].u = 0.249f;
    corners[1].v = 0.376f;
    corners[2].u = 0.126f;
    corners[2].v = 0.749f;
    corners[3].u = 0.249f;
    corners[3].v = 0.749f;
#undef SHEET
