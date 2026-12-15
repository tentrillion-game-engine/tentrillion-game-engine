#ifndef TENTRILLIONGAMEENGINE_TENVULKANERRORS_HPP
#define TENTRILLIONGAMEENGINE_TENVULKANERRORS_HPP

#include <exception>

class tentrillion_base_exception : std::exception
{
public:
    explicit tentrillion_base_exception(const char* reason) { this->reason = reason; }
    [[nodiscard]] const char* what() const noexcept override { return this->reason; }

private:
    const char* reason{nullptr};
};

class tentrillion_no_vulkan_device_available : tentrillion_base_exception
{
public:
    explicit tentrillion_no_vulkan_device_available(const char* reason) : tentrillion_base_exception(reason)
    {
    }
};

class tentrillion_reference_is_null : tentrillion_base_exception
{
public:
    explicit tentrillion_reference_is_null(const char* reason)
        : tentrillion_base_exception(reason)
    {
    }
};

#ifdef __linux__
class tentrillion_no_xdg_session : tentrillion_base_exception
{
public:
    explicit tentrillion_no_xdg_session(const char* reason)
        : tentrillion_base_exception(reason)
    {
    }
};
#endif

#endif
