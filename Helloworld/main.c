#include <stdio.h>
#include <stdlib.h>
#include <CL/cl.h>

/*

Name: OpenCL Hello World Application
Description: Transfering string message between host and device.

Steps:
1. Setting up the OpenCL environment.
2. Creating and executing a simple kernel.
3. Transferring data between host and device.

Functions Used: 

OpenCL Context and Buffer Management
    clCreateContext
    clCreateCommandQueue
    clCreateBuffer
    clEnqueueWriteBuffer

Kernel Specific Functions

    clCreateProgramWithSource (Using source readMessage function)
    clBuildProgram

Calling Kernel Function
    clCreateKernel
    clSetKernelArg (Send the message to be passed to kernel function)
    clEnqueueNDRangeKernel (Execute the kernel function with the required work item count)
    The function will print the message within the kernel
    To read back the message we can call clEnqueueReadBuffer and print it on our console.

Cleanup Memory, Kernel, Buffer and Context Objects with below functions:

    clReleaseMemObject(messageBuffer);
    clReleaseKernel(kernel);
    clReleaseProgram(program);
    clReleaseCommandQueue(commandQueue);
    clReleaseContext(context);

1️⃣ What is cl_context?

Think of cl_context as a container for everything related to your OpenCL program:

Devices (CPU, GPU, FPGA, etc.)

Memory objects (buffers, images)

Command queues (where kernels are scheduled)

Program objects (compiled kernels)

It groups all these resources together so OpenCL knows they belong to the same “execution environment.”

| OpenCL concept             | Kitchen analogy                                                                      |
| -------------------------- | ------------------------------------------------------------------------------------ |
| `cl_context`               | The kitchen itself — all appliances, ingredients, and tools are inside this kitchen. |
| `cl_device`                | A specific appliance — oven, stove, or fridge.                                       |
| `cl_command_queue`         | The chef’s task list — instructions sent to the appliance.                           |
| `cl_mem`                   | Ingredients — buffers, images, etc.                                                  |
| `cl_program` / `cl_kernel` | Recipes — compiled code you can run on appliances.                                   |

*/
#include <CL/cl.h>
#include <stdio.h>
#include <stdlib.h>


int main() {
    // 1. Get Platform and Device
    cl_platform_id platform_id = NULL;
    cl_device_id device_id = NULL;
    cl_uint ret_num_platforms, ret_num_devices;
    cl_int err = CL_SUCCESS;
    cl_int ret1;

    clGetPlatformIDs(1, &platform_id, &ret_num_platforms);
    clGetDeviceIDs(platform_id, CL_DEVICE_TYPE_GPU, 1, &device_id, &ret_num_devices);
    printf("Platform id = %p ",(void*)platform_id);
    printf("num of platforms = %u",ret_num_platforms);
    printf("device id = %p ",(void*)device_id);
    printf("ret num devices = %u ",ret_num_devices);

    char platform_name[128];
    ret1 = clGetPlatformInfo(platform_id, CL_PLATFORM_NAME, sizeof(platform_name), platform_name, NULL);
    if (ret1 == CL_SUCCESS)
        printf("Platform Name: %s\n", platform_name);


    // 2. Create Context
    cl_context context = clCreateContext(NULL, 1, &device_id, NULL, NULL, &err);
    if (err != CL_SUCCESS) {
        fprintf(stderr, "Error creating context\n");
        return 1;
    }

    // 3. Create Command Queue
    cl_command_queue command_queue = clCreateCommandQueue(context, device_id, 0, &err);
    if (err != CL_SUCCESS) {
        fprintf(stderr, "Error creating command queue\n");
        return 1;
    }

    // 4. Create Kernel
    const char *kernelSource = "__kernel void hello() {"
                               "   printf(\"Hello from OpenCL!\\n\");"
                               "}";
    cl_program program = clCreateProgramWithSource(context, 1, (const char **)&kernelSource, NULL, &err);
    if (err != CL_SUCCESS) {
        fprintf(stderr, "Error creating program\n");
        return 1;
    }

    err = clBuildProgram(program, 1, &device_id, NULL, NULL, NULL);
    if (err != CL_SUCCESS) {
        char build_log[1024];
        size_t log_size;
        clGetProgramBuildInfo(program, device_id, CL_PROGRAM_BUILD_LOG, sizeof(build_log), build_log, &log_size);
        fprintf(stderr, "Error building program:\n%s\n", build_log);
        return 1;
    }

    // 5. Create Kernel Function
    cl_kernel kernel = clCreateKernel(program, "hello", &err);
    if (err != CL_SUCCESS) {
        fprintf(stderr, "Error creating kernel\n");
        return 1;
    }

    // 6. Enqueue Kernel
    err = clEnqueueTask(command_queue, kernel, 0, NULL, NULL);
    if (err != CL_SUCCESS) {
        fprintf(stderr, "Error enqueuing kernel\n");
        return 1;
    }

    // 7. Finish Execution
    clFinish(command_queue);

    // 8. Release Resources
    clReleaseKernel(kernel);
    clReleaseProgram(program);
    clReleaseCommandQueue(command_queue);
    clReleaseContext(context);

    return 0;
}
