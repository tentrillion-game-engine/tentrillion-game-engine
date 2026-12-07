#include "tentrillion_window.hpp"
#include "GLFW/glfw3.h"

#include <cstdint>

#include <tentrillion_constants.hpp>

tentrillion_window::tentrillion_window(const char *application_title,
									   const int32_t &window_width,
									   const int32_t &window_height)
	: window_width(window_width), window_height(window_height) {

	if (!glfwInit()) {
		
	}
#ifdef TENTRILLION_VULKAN
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
#endif

#ifdef TENTRILLION_OPENGL

#endif
}
