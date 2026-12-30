// This file is part of hagane.

// Copyright © 2026 yahagikimuthi

// hagane is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// hagane is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with hagane. If not, see
// <https://www.gnu.org/licenses/>.

#include "hgn/command.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <functional>
#include <ranges>

#include <vulkan/vulkan.h>

#include "hgn/buffer.hpp"
#include "hgn/builder/command/begin_render.hpp"
#include "hgn/builder/command/buffer_barrier.hpp"
#include "hgn/builder/command/image_barrier.hpp"
#include "hgn/compute.hpp"
#include "hgn/descriptor.hpp"
#include "hgn/enums.hpp"
#include "hgn/image.hpp"
#include "hgn/raii/command.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/rendering.hpp"

namespace hgn {}