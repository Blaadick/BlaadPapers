// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module cli;

import std;
import :ApplyOption;
import :Flag;
import :Option;

ApplyOption::ApplyOption(
    sptr<WallpaperRepository> wallpaperRepository,
    sptr<util::Logger> logger
) : Option("Sets the wallpaper"), wallpaperRepository(std::move(wallpaperRepository)), logger(std::move(logger)) {}

auto ApplyOption::getUsageStrings() const noexcept -> std::vector<std::string_view> {
    return {"<wallpaper_id>"};
}

auto ApplyOption::execute(
    const std::vector<std::string_view>& arguments,
    const std::unordered_set<sptr<Flag>>& flags
) -> int {
    if(arguments.empty()) {
        logger->logWarning("Wallpaper id expected");
        return 1;
    }

    auto result = wallpaperRepository->apply(arguments[0]);
    if(result.has_value()) {
        logger->logInfo(std::format("Wallpaper \"{}\" applied", arguments[0]));
        return 0;
    }

    logger->logError(std::format("Failed to apply wallpaper \"{}\": {}", arguments[0], result.error()));
    return 2;
}
