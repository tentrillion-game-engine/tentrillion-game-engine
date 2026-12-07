# TENTRILLION GAME ENGINE: ADVANCED GPU MATHEMATICS SECTION
# An extremely optimized game engine written
# from scratch in Vulkan, OpenGL, SDL and OpenAL.
#
# Copyright (c) 2026 Thefirey33

find_package(CUDAToolkit)
find_package(OpenCL)

set(TENTRILLION_BASIC_MATH_TARGETS
        basic/tentrillion_math.cpp
        basic/tentrillion_math_operators.cpp
)

set(TENTRILLION_BASIC_MATH_LIBRARY "tentrillion_basic_math")
add_library(${TENTRILLION_BASIC_MATH_LIBRARY} SHARED ${TENTRILLION_BASIC_MATH_TARGETS})
target_include_directories(${TENTRILLION_BASIC_MATH_LIBRARY} PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/basic>
        $<INSTALL_INTERFACE:/shared/math/basic>
)
