// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

export module blaadpapers:ShellExecutor;

import std;
import :Wallpaper;

export class ShellExecutor final {
public:
    auto execute(const std::string& command, std::span<const std::string> customEnv = {}) const -> std::expected<int, std::string>;

    auto executeWithWallpaperData(const std::string& command, const Wallpaper& wallpaper) const -> std::expected<int, std::string>;
};
