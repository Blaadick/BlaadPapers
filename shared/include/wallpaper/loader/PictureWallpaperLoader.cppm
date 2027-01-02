// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

export module blaadpapers:PictureWallpaperLoader;

import std;
import :Config;
import :Pointers;
import :Wallpaper;
import :WallpaperData;
import :WallpaperLoader;

export class PictureWallpaperLoader final : public WallpaperLoader {
public:
    explicit PictureWallpaperLoader(sptr<Config> config);

    auto installWallpaper(
        const std::filesystem::path& filePath,
        std::optional<WallpaperData> wallpaperData
    ) const -> std::expected<sptr<Wallpaper>, std::string> override;

    auto loadWallpaper(std::filesystem::path wallpaperFilePath) const -> std::expected<sptr<Wallpaper>, std::string> override;
};
