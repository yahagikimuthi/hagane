module;

#include "vma/vk_mem_alloc.h"

export module vma;

export {
    using ::VmaAllocationInfo;

    using ::vmaGetAllocationInfo;

    using ::VmaAllocationCreateFlagBits;

    using ::VmaMemoryUsage;

    using ::vmaCreateAllocator;

    using ::VmaAllocatorCreateInfo;

    using ::vmaCreateBuffer;

    using ::VmaAllocationCreateInfo;

    using ::vmaCreateImage;

    using ::vmaDestroyBuffer;

    using ::vmaDestroyImage;

    using ::VmaAllocation_T;

    using ::VmaAllocator_T;

    using ::vmaDestroyAllocator;
}