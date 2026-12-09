# TENTRILLION GAME ENGINE: ADVANCED GPU MATHEMATICS SECTION
# An extremely optimized game engine written
# from scratch in Vulkan, OpenGL, SDL and OpenAL.
#
# Copyright (c) 2026 Thefirey33

if(NOT APPLE)
        find_package(CUDAToolkit REQUIRED)
        find_package(OpenCL REQUIRED)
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
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<${APPLE}:${CMAKE_CURRENT_SOURCE_DIR}/macosx/metal-cpp>
        $<INSTALL_INTERFACE:/shared/math/include>
)

if (APPLE)
        target_link_libraries(${TENTRILLION_MATH_LIBRARY} PRIVATE
                ${MetalLibrary}
                ${QuartzCoreLibrary}
                ${FoundationLibrary}
        )
endif ()
