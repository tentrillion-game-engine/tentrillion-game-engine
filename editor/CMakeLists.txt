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

if (APPLE)
    qt_add_executable(${TENTRILLION_EDITOR_APPLICATION} MACOSX_BUNDLE
            ${TENTRILLION_EDITOR_TARGETS}
    )

    set_target_properties(${TENTRIllION_EDITOR_APPLICATION} PROPERTIES
            MACOSX_BUNDLE_GUI_IDENTIFIER "net.firey.Tenditor"
            MACOSX_BUNDLE_BUNDLE_NAME "MyApp"
            MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    )
elseif (WIN32)
    qt_add_executable(${TENTRILLION_EDITOR_APPLICATION} WIN32
            ${TENTRILLION_EDITOR_TARGETS}
    )
else ()

endif ()
target_link_libraries(${TENTRILLION_EDITOR_APPLICATION} PRIVATE Qt6::Core)