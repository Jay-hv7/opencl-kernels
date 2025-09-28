#include <CL/cl.h>
#include <stdio.h>
#include <stdlib.h>

// Function to perform vector addition
void perform_vector_addition(cl_context context, cl_command_queue queue, cl_program program, float* A, float* B, float* C, int N) 
{
    // Memory allocation
    cl_mem bufferA = clCreateBuffer(context, CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, N * sizeof(float), A, NULL);
    cl_mem bufferB = clCreateBuffer(context, CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, N * sizeof(float), B, NULL);
    cl_mem bufferC = clCreateBuffer(context, CL_MEM_WRITE_ONLY, N * sizeof(float), NULL, NULL);

    // Kernel setup
    cl_kernel kernel = clCreateKernel(program, "vector_add", NULL);
    clSetKernelArg(kernel, 0, sizeof(cl_mem), &bufferA);
    clSetKernelArg(kernel, 1, sizeof(cl_mem), &bufferB);
    clSetKernelArg(kernel, 2, sizeof(cl_mem), &bufferC);
    clSetKernelArg(kernel, 3, 64 * sizeof(float), NULL); // Local memory size for localA
    clSetKernelArg(kernel, 4, 64 * sizeof(float), NULL); // Local memory size for localB

    // Execute kernel
    size_t globalSize = N;
    size_t localSize = 64;
    cl_event kernel_event;
    clEnqueueNDRangeKernel(queue, kernel, 1, NULL, &globalSize, &localSize, 0, NULL, &kernel_event);

    // Read the result
    clEnqueueReadBuffer(queue, bufferC, CL_TRUE, 0, N * sizeof(float), C, 1, &kernel_event, NULL);

    // Cleanup
    clReleaseMemObject(bufferA);
    clReleaseMemObject(bufferB);
    clReleaseMemObject(bufferC);
    clReleaseKernel(kernel);
}

int main() 
{
    // Initialize data
    int N = 1024;
    float *A = (float*)malloc(N * sizeof(float));
    float *B = (float*)malloc(N * sizeof(float));
    float *C = (float*)malloc(N * sizeof(float));
    for (int i = 0; i < N; i++) 
    {
        A[i] = i;
        B[i] = i * 2;
    }

    // Platform and device setup
    cl_platform_id platform;
    cl_device_id device;
    clGetPlatformIDs(1, &platform, NULL);
    clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 1, &device, NULL);

    // Context and command queue
    cl_context context = clCreateContext(NULL, 1, &device, NULL, NULL, NULL);
    cl_command_queue queue = clCreateCommandQueue(context, device, CL_QUEUE_PROFILING_ENABLE, NULL);

    // Program setup
    const char *kernelSource = "__kernel void vector_add(__global const float* A, __global const float* B, __global float* C, __local float* localA, __local float* localB) { \
        int global_id = get_global_id(0); \
        int local_id = get_local_id(0); \
        int group_size = get_local_size(0); \
        localA[local_id] = A[global_id]; \
        localB[local_id] = B[global_id]; \
        barrier(CLK_LOCAL_MEM_FENCE); \
        C[global_id] = localA[local_id] + localB[local_id]; \
    }";
    cl_program program = clCreateProgramWithSource(context, 1, &kernelSource, NULL, NULL);
    clBuildProgram(program, 1, &device, NULL, NULL, NULL);

    // Perform vector addition
    perform_vector_addition(context, queue, program, A, B, C, N);

    // Print the result
    for (int i = 0; i < 10; i++) 
    {
        printf("%f + %f = %f\n", A[i], B[i], C[i]);
    }

    // Cleanup
    clReleaseProgram(program);
    clReleaseCommandQueue(queue);
    clReleaseContext(context);
    free(A);
    free(B);
    free(C);

    return 0;
}



/*
cmake -A x64 -S . -B .\build -D CMAKE_TOOLCHAIN_FILE=C:\Users\mgmal\vcpkg\scripts\buildsystems\vcpkg.cmake

To build the application, we will have to run the build command.

Build the application by invoking the below command
cmake --build .\build --config Release

Our application has been built and output is in release folder

Now we can execute the application.
*/
//Application has been exuted as expected.
