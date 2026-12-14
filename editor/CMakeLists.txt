# TENTRILLION GAME ENGINE: EDITOR SECTION
# An extremely optimized game engine written
# from scratch in Vulkan, OpenGL, SDL and OpenAL.
#
# Copyright (c) 2026 Thefirey33

set(TENTRILLION_EDITOR_APPLICATION "tenditor")
find_package(Qt6 COMPONENTS Widgets REQUIRED)

set(TENTRILLION_EDITOR_TARGETS
    src/main.cpp
)
qt_standard_project_setup()

set(EDITOR_APPLICATION_BUNDLE_FLAG "")
if (APPLE)
    set(EDITOR_APPLICATION_BUNDLE_FLAG MACOSX_BUNDLE)
elseif (WIN32)
    set(EDITOR_APPLICATION_BUNDLE_FLAG WIN32)
endif ()

qt_add_executable(${TENTRILLION_EDITOR_APPLICATION} ${EDITOR_APPLICATION_BUNDLE_FLAG}
        ${TENTRILLION_EDITOR_TARGETS}
)
target_link_libraries(${TENTRILLION_EDITOR_APPLICATION} PRIVATE Qt6::Core)
