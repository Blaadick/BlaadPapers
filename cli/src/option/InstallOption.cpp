// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module cli;

import std;
import :Flag;
import :InstallOption;
import :Option;

namespace fs = std::filesystem;

InstallOption::InstallOption(
    sptr<WallpaperLoaderManager> wallpaperLoaderManager,
    sptr<FetchManager> fetchManager,
    sptr<Config> config,
    sptr<util::Logger> logger
) : Option("Installs file(s) to the wallpapers folder; Downloads file(s) from internet and install them"), wallpaperLoaderManager(std::move(wallpaperLoaderManager)), fetchManager(std::move(fetchManager)), config(std::move(config)), logger(std::move(logger)) {}

auto InstallOption::getUsageStrings() const noexcept -> std::vector<std::string_view> {
    return {"<file/URI...>", "./Downloads/some_file.ext https://example.com/some_file.ext"};
}

auto InstallOption::execute(
    const std::vector<std::string_view>& arguments,
    const std::unordered_set<sptr<Flag>>& flags
) -> int {
    if(arguments.empty()) {
        logger->logWarning("One or more URI expected");
        return 1;
    }

    std::vector<fs::path> filePaths;
    std::vector<Uri> uris;

    for(auto& argument : arguments) {
        if(std::filesystem::exists(argument)) {
            filePaths.emplace_back(argument);
            continue;
        }

        auto uri = Uri::parse(std::string(argument));
        if(uri.has_value()) {
            uris.emplace_back(std::move(*uri));
        } else {
            logger->logWarning(std::format("File \"{}\" does not exists", argument));
        }
    }

    for(auto& path : filePaths) {
        auto wallpaper = wallpaperLoaderManager->installWallpaper(path);
        if(!wallpaper.has_value()) {
            logger->logWarning(std::format("Failed to install \"{}\": {}", path.filename(), wallpaper.error()));
        }
    }

    for(auto& uri : uris) {
        auto downloadedFilePath = fetchManager->fetchFile(uri, util::localDownloadsDir());
        if(!downloadedFilePath.has_value()) {
            logger->logWarning(std::format("Failed to download file from \"{}\": {}", uri, downloadedFilePath.error()));
            continue;
        }

        auto wallpaper = wallpaperLoaderManager->installWallpaper(*downloadedFilePath);
        if(!wallpaper.has_value()) {
            logger->logWarning(std::format("Failed to install \"{}\": {}", downloadedFilePath->filename(), wallpaper.error()));
        }

        fs::remove(*downloadedFilePath);
    }

    return 0;
}
