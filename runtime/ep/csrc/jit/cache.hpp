// SPDX-FileCopyrightText: Copyright (c) 2025 DeepSeek
// SPDX-FileCopyrightText: Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
// SPDX-License-Identifier: MIT AND Apache-2.0

#pragma once

#include <filesystem>
#include <memory>
#include <unordered_map>

#include "kernel_runtime.hpp"

namespace nixl::runtime::ep::jit {

class KernelRuntimeCache {
public:
    KernelRuntimeCache() = default;

    std::shared_ptr<KernelRuntime> find(const std::string& kernel_signature) const {
        const auto iterator = cache.find(kernel_signature);
        return iterator == cache.end() ? nullptr : iterator->second;
    }

    std::shared_ptr<KernelRuntime> get(const std::string& kernel_signature, const std::filesystem::path& dir_path) {
        // Hit the runtime cache
        if (const auto runtime = find(kernel_signature); runtime != nullptr)
            return runtime;

        if (KernelRuntime::check_validity(dir_path))
            return cache[kernel_signature] = std::make_shared<KernelRuntime>(dir_path);
        return nullptr;
    }

private:
    std::unordered_map<std::string, std::shared_ptr<KernelRuntime>> cache;
};

static auto kernel_runtime_cache = std::make_shared<KernelRuntimeCache>();

} // namespace nixl::runtime::ep::jit
