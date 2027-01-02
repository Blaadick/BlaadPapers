// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module blaadpapers;

import std;
import :Config;
import :FileType;
import :Ffmpeg;
import :Pointers;
import :VideoWallpaper;
import :VideoWallpaperLoader;
import :Wallpaper;
import :WallpaperData;
import :WallpaperLoader;

namespace fs = std::filesystem;

VideoWallpaperLoader::VideoWallpaperLoader(sptr<Config> config) : WallpaperLoader(
    std::move(config),
    {&file::mp4, &file::webm, &file::mkv}
) {}

auto VideoWallpaperLoader::installWallpaper(
    const std::filesystem::path& filePath,
    std::optional<WallpaperData> wallpaperData
) const -> std::expected<sptr<Wallpaper>, std::string> {
    auto wallpaperId = filePath.stem().string();
    auto wallpaperDirPath = config->getWallpapersFolder() / wallpaperId;
    auto wallpaperFilePath = wallpaperDirPath / ("wallpaper" + filePath.extension().string());
    auto wallpaperDataFilePath = wallpaperDirPath / "data.json";

    if(!wallpaperData) {
        wallpaperData = getDefaultWallpaperData(wallpaperId);
    }

    if(fs::exists(wallpaperDirPath)) {
        return std::unexpected("Wallpaper with same id already exists");
    }

    if(!fs::create_directory(wallpaperDirPath)) {
        return std::unexpected("Failed to create wallpaper directory");
    }

    if(!fs::copy_file(filePath, wallpaperFilePath)) {
        fs::remove_all(wallpaperDirPath);
        return std::unexpected("Failed to copy wallpaper file");
    }

    if(!saveWallpaperData(wallpaperDataFilePath, *wallpaperData)) {
        fs::remove_all(wallpaperDirPath);
        return std::unexpected("Failed to save wallpaper data");
    }

    auto videoData = getVideoData(wallpaperFilePath);
    if(!videoData.has_value()) {
        fs::remove_all(wallpaperDirPath);
        return std::unexpected("Failed to decode video data");
    }

    return std::make_shared<VideoWallpaper>(
        std::move(wallpaperFilePath),
        std::move(wallpaperId),
        std::move(wallpaperData->name),
        std::move(wallpaperData->source),
        std::move(wallpaperData->tags),
        videoData->resolution,
        videoData->frameRate
    );
}

auto VideoWallpaperLoader::loadWallpaper(std::filesystem::path wallpaperFilePath) const -> std::expected<sptr<Wallpaper>, std::string> {
    auto wallpaperDirPath = wallpaperFilePath.parent_path();
    auto wallpaperDataFilePath = wallpaperDirPath / "data.json";
    auto wallpaperId = wallpaperDirPath.stem().string();

    auto wallpaperData = loadWallpaperData(wallpaperDataFilePath);
    if(!wallpaperData.has_value()) {
        return std::unexpected("Failed to load wallpaper data");
    }

    auto videoData = getVideoData(wallpaperFilePath);
    if(!videoData.has_value()) {
        return std::unexpected("Failed to decode video data");
    }

    return std::make_shared<VideoWallpaper>(
        std::move(wallpaperFilePath),
        std::move(wallpaperId),
        std::move(wallpaperData->name),
        std::move(wallpaperData->source),
        std::move(wallpaperData->tags),
        videoData->resolution,
        videoData->frameRate
    );
}
