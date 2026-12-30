cmake_minimum_required(VERSION 3.30)

project(hgn
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Vulkan REQUIRED)

add_library(hgn STATIC
    src/allocator.cpp
    src/hgn.cpp
    src/instance.cpp
    src/vk_mem_alloc.cpp
    src/buffer.cpp
    src/raii/hardware.cpp
    src/raii/buffer.cpp
    src/raii/command.cpp
    src/builder/allocator/buffer.cpp
    src/builder/allocator/image.cpp
    src/builder/command/begin_render.cpp
    src/builder/command/buffer_barrier.cpp
    src/builder/command/image_barrier.cpp
    src/builder/device/descriptor_pool.cpp
    src/builder/device/descriptor.cpp
    src/builder/device/image_view.cpp
    src/builder/device/pipeline_layout.cpp
    src/builder/device/pipeline.cpp
    src/builder/device/swapchain.cpp
    src/builder/descriptor.cpp
    src/builder/queue.cpp
    src/raii/image.cpp
    src/raii/rendering.cpp
    src/raii/sync.cpp
    src/command.cpp
    src/compute.cpp
    src/descriptor_pool.cpp
    src/descriptor.cpp
    src/device.cpp
    src/enums.cpp
    src/image.cpp
    src/physical.cpp
    src/queue.cpp
    src/rendering.cpp
    src/surface.cpp
    src/swapchain.cpp
    src/sync.cpp
)

add_library(hgn::hgn ALIAS hgn)

target_include_directories(hgn PUBLIC
${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(hgn PUBLIC
    Vulkan::Vulkan
)

if(PROJECT_IS_TOP_LEVEL)
    add_executable(main.exe)
    target_compile_options(main.exe PRIVATE
        -Wall
        -Werror
        -Wextra
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wpedantic
        -Wunreachable-code
        -Wimplicit-fallthrough
        -Wnoexcept
        -fcf-protection
        -mtune=native
        -march=native
        -flto
        -fcontracts
        $<$<CONFIG:Release>:-O2>
        $<$<CONFIG:Debug>:-O0>
        $<$<CONFIG:Debug>:-D_GLIBCXX_DEBUG>
        $<$<CONFIG:Debug>:-D_GLIBCXX_ASSERTIONS>
        $<$<CONFIG:Debug>:-D_FORTIFY_SOURCE=2>
        $<$<CONFIG:Debug>:-fstack-protector-strong>
        $<$<CONFIG:Debug>:-fstack-clash-protection>
        $<$<CONFIG:Debug>:-fsanitize=address,undefined,float-divide-by-zero,float-cast-overflow>
        $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
    )
        target_link_options(main.exe PRIVATE
        -fcontracts
        $<$<CONFIG:Debug>:-fsanitize=address,undefined,float-divide-by-zero,float-cast-overflow>
    )

    target_sources(main.exe PRIVATE src/main.cpp)
    target_link_libraries(main.exe PRIVATE
        hgn
    )
    target_include_directories(main.exe PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
endif()