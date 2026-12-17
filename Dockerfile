# When life gives you Docker,
# Make an easy builder so people don't have to mess with the hell of configuring this engine.
#
# ~ Thefirey33


FROM alpine:latest AS builder
WORKDIR /build

# Install the whole suite of libraries and dependencies currently required by the TenTrillion.
RUN apk update && \
    apk add --no-cache \
    # Base build libraries. \
    build-base \
    cmake \
    ninja \
    pkgconfig \
    git \
    # OpenCL Development libraries. \
    opencl-headers \
    opencl-dev \
    clinfo \
    # Vulkan Development libraries. \
    vulkan-headers \
    vulkan-loader-dev \
    vulkan-validation-layers-dev \
    vulkan-utility-libraries-dev \
    vulkan-tools \
    shaderc-dev \
    glslang-dev \
    spirv-headers \
    spirv-tools-dev \
    mesa-dev \
    # Audio processing (OpenAL) development libraries. \
    openal-soft-dev \
    # Install the Qt development suite, this is required for the TenTrillion Editor. \
    $(apk search -q 'qt6-*-dev')  \
    && \
    rm -rf /var/cache/apk/*

COPY . .
RUN git submodule update --init --recursive && \
    cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build -j$(nproc)

FROM scratch AS export
COPY --from=builder /build /