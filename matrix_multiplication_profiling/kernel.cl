__kernel void matrix_multiply(__global float *matrix_a, __global float *matrix_b, __global float *matrix_c, int MATRIX_SIZE)
{
    int i = get_global_id(0);
    int j = get_global_id(1);

    matrix_c[(i * MATRIX_SIZE) + j] = 0;

    for (int k = 0; k < MATRIX_SIZE; k++)
    {
        matrix_c[(i * MATRIX_SIZE) + j] += (matrix_a[(i * MATRIX_SIZE) + k] * matrix_b[(k * MATRIX_SIZE) + j]);
    }
}