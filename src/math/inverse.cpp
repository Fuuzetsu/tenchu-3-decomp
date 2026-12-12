#include "game_math.h"

typedef float AugmentedRow[8];

extern float fabs(float value);

void swapRows(unsigned a, unsigned b, AugmentedRow *matrix)
{
    for (unsigned col = 0; col < 8; ++col) {
        float value = matrix[a][col];
        matrix[a][col] = matrix[b][col];
        matrix[b][col] = value;
    }
}

void scaleRow(float factor, unsigned row, AugmentedRow *matrix)
{
    for (unsigned col = 0; col < 8; ++col)
        matrix[row][col] = factor * matrix[row][col];
}

void addScaledRow(float factor, unsigned from, unsigned to, AugmentedRow *matrix)
{
    for (unsigned col = 0; col < 8; ++col)
        matrix[to][col] = matrix[to][col] + factor * matrix[from][col];
}

float reduceColumn(int *pivots, unsigned row, unsigned col, AugmentedRow *matrix)
{
    float det = 1.0f;
    float maximum = fabs(matrix[row][col]);
    unsigned pivotIndex = row;
    int search = 1;

    while (search) {
        search = 0;
        for (unsigned i = row + 1; i < 4; ++i) {
            float candidate = fabs(matrix[i][col]);
            if (candidate > maximum) {
                maximum = candidate;
                pivotIndex = i;
            }
        }
        if (maximum == 0.0f && col < 2) {
            ++col;
            search = 1;
            maximum = fabs(matrix[row][col]);
            pivotIndex = row;
        }
    }

    if (maximum > 0.0f) {
        pivots[row] = col;
        if (pivotIndex != row) {
            swapRows(row, pivotIndex, matrix);
            det = -det;
        }
        float factor = matrix[row][col];
        det = factor * det;
        factor = 1.0f / factor;
        scaleRow(factor, row, matrix);
        matrix[row][col] = 1.0f;
        for (unsigned below = row + 1; below < 4; ++below) {
            factor = -matrix[below][col];
            addScaledRow(factor, row, below, matrix);
            matrix[below][col] = 0.0f;
        }
        // Both tests use the row in the original.
        if (row < 3 && row < 3)
            det *= reduceColumn(pivots, row + 1, col + 1, matrix);
    } else {
        for (unsigned rest = row; rest < 4; ++rest)
            pivots[rest] = -1;
        return 0.0f;
    }
    return det;
}

void reduceMatrix(AugmentedRow *matrix)
{
    int pivots[4];
    reduceColumn(pivots, 0, 0, matrix);
    for (unsigned row = 3; row > 0; --row) {
        int col = pivots[row];
        if (col != -1) {
            for (unsigned above = 0; above < row; ++above) {
                float factor = -matrix[above][col];
                addScaledRow(factor, row, above, matrix);
                matrix[above][col] = 0.0f;
            }
        }
    }
}

void invertMatrix(const Matrix4 *in, Matrix4 *out)
{
    AugmentedRow work[4];
    unsigned r, srcCol;
    for (r = 0; r < 4; ++r) {
        for (srcCol = 0; srcCol < 4; ++srcCol)
            work[r][srcCol] = in->elements[r][srcCol];
        for (srcCol = 4; srcCol < 8; ++srcCol) {
            if (srcCol == r + 4)
                work[r][srcCol] = 1.0f;
            else
                work[r][srcCol] = 0.0f;
        }
    }

    reduceMatrix(work);
    for (r = 0; r < 4; ++r) {
        for (unsigned dstCol = 0; dstCol < 4; ++dstCol)
            out->elements[r][dstCol] = work[r][dstCol + 4];
    }
}
