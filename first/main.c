//Standard includes

#include <stdio.h>

//OpenCL includes

#include <CL/cl.h>

int main()
{
    cl_int CL_err = CL_SUCCESS;

    cl_uint numPlatforms = 0;

    CL_err = clGetPlatformIDs(0, NULL, &numPlatforms);

    if(CL_err == CL_SUCCESS)
        printf("Plaforms Found: %u\n", numPlatforms);
    else
        printf("Error while calling clGetPlatformIDs : %d\n", CL_err);

    return 0;
}

/*
To Compile we would use cmake command.
CMakeLists.txt has been generated in the same folder


cmake -A x64 -S . -B .\build -D CMAKE_TOOLCHAIN_FILE=<vcpkgdir>\scripts\buildsystems\vcpkg.cmake

The base vcpkg dir for this computer is C:\Users\username\vcpkg

cmake -A x64 -S . -B .\build -D CMAKE_TOOLCHAIN_FILE=C:\Users\username\vcpkg\scripts\buildsystems\vcpkg.cmake

To build the application, we will have to run the build command.

Build the application by invoking the below command
cmake --build .\build --config Release

Our application has been built and output is in release folder

Now we can execute the application.

Platforms Found: 1

*/