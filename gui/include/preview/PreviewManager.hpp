// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "generator/PreviewGenerator.hpp"

import blaadpapers;
import std;

class PreviewManager final {
public:
    explicit PreviewManager(sptr<util::Logger> logger);

    void createAndSavePreviews(const Wallpaper& wallpaper) const;

    template<std::derived_from<Wallpaper> T>
    void addGenerator(uptr<PreviewGenerator> generator) noexcept {
        generators.emplace(typeid(T), std::move(generator));
    }

private:
    std::unordered_map<std::type_index, uptr<PreviewGenerator>> generators;
    sptr<util::Logger> logger;
};
