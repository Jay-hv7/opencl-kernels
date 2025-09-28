-  Reference OPENCL  programming coursera and opencl programming by example book 
-  setup :
- Install winget and visual studio code from microsoft app store

- Microsoft App Store https://apps.microsoft.com/detail/9nblggh4nns1?hl=en-US

- Visual Studio 2022 Build Tools https://winstall.app/apps/Microsoft.VisualStudio.2022.BuildTools
- instll Git: winget install Git.Git
- install CMake : winget install Kitware.CMake
-  install vscode: winget install "Visual Studio Code" -- source msstore
-  install versioning package: git clone https://github.com/microsoft/vcpkg.git
-  .\bootstrap-vcpkg.bat- 
-  .\vcpkg.exe --triplet=x64-windows install opencl  
 
-  setx PATH "$env:PATH;C:\Program Files\CMake\bin"
-  setx VCPKG_VISUAL_STUDIO_PATH "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools" -->


## compile commands

-   To Compile we would use cmake command.
- CMakeLists.txt has to be placed in respective project folder


- cmake -A x64 -S . -B .\build -D CMAKE_TOOLCHAIN_FILE=<vcpkgdir>\scripts\buildsystems\vcpkg.cmake

- The base vcpkg dir for this computer is C:\Users\username\vcpkg

- cmake -A x64 -S . -B .\build -D CMAKE_TOOLCHAIN_FILE=C:\Users\username\vcpkg\scripts\buildsystems\vcpkg.cmake

- To build the application, we will have to run the build command.

- Build the application by invoking the below command
- cmake --build .\build --config Release

- Our application has been built and output is in release folder



## Execution

- cd build\Release 
- run .exe file to see the results of the application

# Profiling with Nsight Systems only for CUDA programs
- install cuda tool kit https://developer.nvidia.com/cuda-13-0-0-download-archive?target_os=Windows&target_arch=x86_64&target_version=11&target_type=exe_local
- Install https://developer.nvidia.com/nsight-systems/get-started for windows (I am using AMD CPU and NVidia RTX 5070)
- setx Path "$($env:Path);C:\Program Files\NVIDIA Corporation\Nsight Systems 2025.3.2\target-windows-x64"   or 
- setx PATH "%PATH%;C:\Program Files\NVIDIA Corporation\Nsight Systems 2025.3.2\target-windows-x64"

- nsys profile -o report ./your_program.exe

- Open report.qdrep in Nsight Systems GUI.


# NCU profiling for CUDA
- ncu -o vecadd_report --target-processes all ./vector_add.exe
## *** didn't work for opencl profiling but with in built opencl API it gives kenel execution time

# Opencl profiling with AMDuProfGUI 
- https://www.amd.com/en/developer/uprof/uprof-eula/uprof-5-1-eula.html?filename=AMDuProf-5.1.576.exe
- Open the AMDuProfGUI and give path for .exe application file and working directory it generates report 
- detailed exploration at https://docs.amd.com/r/en-US/57368-uProf-user-guide/Introduction