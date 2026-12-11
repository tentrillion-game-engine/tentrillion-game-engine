# TENTRILLION GAME ENGINE: ADVANCED GPU MATHEMATICS SECTION
# An extremely optimized game engine written
# from scratch in Vulkan, OpenGL, SDL and OpenAL.
#
# Copyright (c) 2026 Thefirey33

if(NOT APPLE)
        find_package(CUDAToolkit)
        find_package(OpenCL REQUIRED)

        if(NOT CUDAToolkit_FOUND)
                message("ATTENTION: If you are using an NVIDIA based graphics card, having the CUDA Toolkit is strongly recommended!")
        else()
                set(TENTRILLION_NVIDIA_CUDA_LIBRARY_DEFINES
                        CUDA::cudart
                        CUDA::cublas
                        CUDA::cufft
                        CUDA::curand
                        CUDA::cusolver
                )
        endif()

else()
        find_library(MetalLibrary Metal REQUIRED)
        find_library(QuartzCoreLibrary QuartzCore REQUIRED)
        find_library(FoundationLibrary Foundation REQUIRED)
endif()

# Initial Mathematics target.

set(TENTRILLION_MATH_LIBRARY_TARGETS
        src/tentrillion_math.cpp
        include/tentrillion_math.hpp
)

set(TENTRILLION_MATH_LIBRARY "tentrillion_math")
add_library(${TENTRILLION_MATH_LIBRARY} SHARED ${TENTRILLION_MATH_LIBRARY_TARGETS})
target_include_directories(${TENTRILLION_MATH_LIBRARY} PRIVATE
        $<$<BOOL:${APPLE}>:${CMAKE_CURRENT_SOURCE_DIR}/macosx/metal-cpp>
        $<$<BOOL:${CUDAToolkit_FOUND}>:${CUDAToolkit_INCLUDE_DIRS}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:/shared/math/include>
        ${OpenCL_INCLUDE_DIRS}
)
target_link_libraries(${TENTRILLION_MATH_LIBRARY} PRIVATE
        $<$<BOOL:${APPLE}>:"${MetalLibrary} ${QuartzCoreLibrary} ${FoundationLibrary}">
        $<$<BOOL:${CUDAToolkit_FOUND}>:${TENTRILLION_NVIDIA_CUDA_LIBRARY_DEFINES}>
        ${OpenCL_LIBRARIES}
)
