// Standard includes
#include <stdio.h>
#include <stdlib.h>

//OpenCL Includes
#include <CL/cl.h>

const int MATRIX_SIZE = 1024;

//We will have an utility function to display  messages 
void EchoMessage(const char *msg)
{
    printf("Msg::[%s]\n", msg);    
}

//We shall write the function load_kernel_source to load kernel source from a file
char *load_kernel_source(const char *filename) 
{
    FILE *file = fopen(filename, "r");
    if (!file) 
    {
        fprintf(stderr, "Error: Could not open kernel file\n");
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    rewind(file);
    char *source = (char*)malloc(size + 1);
    fread(source, 1, size, file);
    source[size] = '\0';
    fclose(file);

    return source;
}

//Now we shall start our main 
int main()
{
    // Initialize OpenCL
    cl_platform_id platform;
    cl_device_id device;
    cl_context context;
    cl_command_queue command_queue;
    cl_program program;
    cl_kernel kernel;

    // Create OpenCL memory buffers
    cl_mem matrix_a_buffer;
    cl_mem matrix_b_buffer;
    cl_mem matrix_c_buffer;

    // Initialize matrices
    float *matrix_a_data = (float *)malloc(MATRIX_SIZE * MATRIX_SIZE * sizeof(float));
    float *matrix_b_data = (float *)malloc(MATRIX_SIZE * MATRIX_SIZE * sizeof(float));
    float *matrix_c_data = (float *)malloc(MATRIX_SIZE * MATRIX_SIZE * sizeof(float));   

    //Initialize OpenCL amd get DeviceID
    cl_int err = clGetPlatformIDs(1, &platform, NULL);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to get platform IDs\n");
        return 1;
    }

    err = clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 1, &device, NULL);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to get device IDs\n");
        return 1;
    }

    //Create Context
    context = clCreateContext(NULL, 1, &device, NULL, NULL, &err);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to create context\n");
        return 1;
    }

    //Create Command Queue
    //command_queue = clCreateCommandQueue(context, device, 0, &err);
    //Add OpenCL Profiling API Support : Step1: Add CL_QUEUE_PROFILING_ENABLE to clCreateCommandQueue
    command_queue = clCreateCommandQueue(context, device, CL_QUEUE_PROFILING_ENABLE, &err);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to create command queue\n");
        return 1;
    }

    // Create OpenCL memory buffers
    matrix_a_buffer = clCreateBuffer(context, CL_MEM_READ_ONLY, MATRIX_SIZE * MATRIX_SIZE * sizeof(float), NULL, &err);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to create buffer for matrix A\n");
        return 1;
    }

    matrix_b_buffer = clCreateBuffer(context, CL_MEM_READ_ONLY, MATRIX_SIZE * MATRIX_SIZE * sizeof(float), NULL, &err);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to create buffer for matrix B\n");
        return 1;
    }

    matrix_c_buffer = clCreateBuffer(context, CL_MEM_WRITE_ONLY, MATRIX_SIZE * MATRIX_SIZE * sizeof(float), NULL, &err);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to create buffer for matrix C\n");
        return 1;
    }

    EchoMessage("Initialize matrices");
    for (int i = 0; i < MATRIX_SIZE; i++) 
    {
        for (int j = 0; j < MATRIX_SIZE; j++) 
        {
            matrix_a_data[(i * MATRIX_SIZE) + j] = (float)rand() / RAND_MAX;
            matrix_b_data[(i * MATRIX_SIZE) + j] = (float)rand() / RAND_MAX;
        }
    }

    EchoMessage("Write matrices to OpenCL memory buffers");
    err = clEnqueueWriteBuffer(command_queue, matrix_a_buffer, CL_TRUE, 0, MATRIX_SIZE * MATRIX_SIZE * sizeof(float), matrix_a_data, 0, NULL, NULL);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to write matrix A to buffer\n");
        return 1;
    }

    EchoMessage("clEnqueueWriteBuffer");
    err = clEnqueueWriteBuffer(command_queue, matrix_b_buffer, CL_TRUE, 0, MATRIX_SIZE * MATRIX_SIZE * sizeof(float), matrix_b_data, 0, NULL, NULL);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to write matrix B to buffer\n");
        return 1;
    }

    EchoMessage("Load kerenel source fom .cl file");
    //Load kerenel source fom .cl file
    char *kernel_source = load_kernel_source("C:\\Jay_projects\\opencl-kernel-resources\\matrix_multiplication_profiling\\kernel.cl");
    if (kernel_source == NULL) 
    {
        printf("Error: Failed to create program\n");
        return 1;
    }

    EchoMessage("clCreateProgramWithSource");
    // Create OpenCL program
    program = clCreateProgramWithSource(context, 1, (const char **)&kernel_source, NULL, &err);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to create program\n");
        return 1;
    }

    EchoMessage("Build OpenCL program");
    // Build OpenCL program
   err = clBuildProgram(program, 1, &device, NULL, NULL, NULL);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to build program\n");

        cl_int err;
        char *build_log;
        size_t build_log_size;

        // Get the build log
        err = clGetProgramBuildInfo(program, device, CL_PROGRAM_BUILD_LOG, 0, NULL, &build_log_size);
        if (err != CL_SUCCESS) 
        {
            printf("Error: Failed to get build log size\n");
            return 1;
        }

        build_log = (char *)malloc(build_log_size);
        err = clGetProgramBuildInfo(program, device, CL_PROGRAM_BUILD_LOG, build_log_size, build_log, NULL);
        if (err != CL_SUCCESS) 
        {
            printf("Error: Failed to get build log\n");
            return 1;
        }

        printf("Build Log:\n%s\n", build_log);

        free(build_log);
        return 1;
    }

    EchoMessage("Create OpenCL kernel::matrix_multiply");
    kernel = clCreateKernel(program, "matrix_multiply", &err);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to create kernel\n");
        return 1;
    }

    // Set OpenCL kernel arguments

    EchoMessage("Set OpenCL kernel arguments[0]: First Buffer");
   err = clSetKernelArg(kernel, 0, sizeof(cl_mem), &matrix_a_buffer);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to set kernel argument for matrix A\n");
        return 1;
    }

    EchoMessage("Set OpenCL kernel arguments[1]: Second Buffer");
    err = clSetKernelArg(kernel, 1, sizeof(cl_mem), &matrix_b_buffer);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to set kernel argument for matrix B\n");
        return 1;
    }

    EchoMessage("Set OpenCL kernel arguments[2]: Resulting Buffer");
    err = clSetKernelArg(kernel, 2, sizeof(cl_mem), &matrix_c_buffer);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to set kernel argument for matrix B\n");
        return 1;
    }
    
    EchoMessage("Set OpenCL kernel arguments[3]: Matrix Size");
    err = clSetKernelArg(kernel, 3, sizeof(int), &MATRIX_SIZE);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to set kernel argument for matrix C\n");
        return 1;
    }
    //Add OpenCL Profiling API Support : Step2: // Create an event for enqueuing kernel
    cl_event event;


    // Execute OpenCL kernel
    EchoMessage("Set OpenCL Execute Kernel");
    size_t global_work_size[2] = {MATRIX_SIZE, MATRIX_SIZE};
    //err = clEnqueueNDRangeKernel(command_queue, kernel, 2, NULL, global_work_size, NULL, 0, NULL, NULL);
    //Add OpenCL Profiling API Support : Step3: // Add event to enqueuing kernel as the last parameter
    err = clEnqueueNDRangeKernel(command_queue, kernel, 2, NULL, global_work_size, NULL, 0, NULL, &event);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to execute kernel\n");
        return 1;
    }

    //Add OpenCL Profiling API Support : Step4: Wait for the kernel to finish
    clWaitForEvents(1, &event);


    //Add OpenCL Profiling API Support : Step5: Get profiling information
    cl_ulong start_time, end_time;
    clGetEventProfilingInfo(event, CL_PROFILING_COMMAND_START, sizeof(cl_ulong), &start_time, NULL);
    clGetEventProfilingInfo(event, CL_PROFILING_COMMAND_END, sizeof(cl_ulong), &end_time, NULL);

    /*
    // Wait for OpenCL kernel to finish
    EchoMessage("Wait for OpenCL kernel to finish");
    err = clFinish(command_queue);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to wait for kernel to finish\n");
        return 1;
    }
    */

    // Read result from OpenCL memory buffer
    EchoMessage("Read result from OpenCL memory buffer");
    err = clEnqueueReadBuffer(command_queue, matrix_c_buffer, CL_TRUE, 0, MATRIX_SIZE * MATRIX_SIZE * sizeof(float), matrix_c_data, 0, NULL, NULL);
    if (err != CL_SUCCESS) 
    {
        printf("Error: Failed to read result from buffer\n");
        return 1;
    }

    // Print the result
    EchoMessage("Print the result of first 10 sets");
    for (int i = 0; i < 10; i++) 
    {
        for (int j = 0; j < 10; j++) 
        {
            printf("%f X %f = %f ", matrix_a_data[(i * MATRIX_SIZE) + j], matrix_b_data[(i * MATRIX_SIZE) + j], matrix_c_data[(i * MATRIX_SIZE) + j]);
        }
        printf("\n");
    }

    //CleanUp
    EchoMessage("Execution and Output Completed::Cleanup being called");
    clReleaseKernel(kernel);
    clReleaseProgram(program);
    clReleaseMemObject(matrix_a_buffer);
    clReleaseMemObject(matrix_b_buffer);
    clReleaseMemObject(matrix_c_buffer);
    clReleaseCommandQueue(command_queue);
    clReleaseContext(context);

    free(matrix_a_data);
    free(matrix_b_data);
    free(matrix_c_data);

    free(kernel_source);

    //Add OpenCL Profiling API Support : Step6: Calculate execution time
    printf("Start time: %llu\nEnd time: %llu\n", start_time, end_time);
    cl_ulong execution_time = end_time - start_time;
    printf("Kernel execution time: %llu ns\n", execution_time);
    EchoMessage("Applicaton Finished...");

    EchoMessage("Applicaton Finished...");

    return 0;
}
