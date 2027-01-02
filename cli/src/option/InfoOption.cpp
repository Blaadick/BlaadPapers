// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module cli;

import std;
import yyjson;
import :Flag;
import :Flags;
import :InfoOption;
import :Option;

InfoOption::InfoOption(
    sptr<WallpaperRepository> wallpaperRepository,
    sptr<util::Logger> logger
) : Option("Shows wallpaper information"), wallpaperRepository(std::move(wallpaperRepository)), logger(std::move(logger)) {}

auto InfoOption::getUsageStrings() const noexcept -> std::vector<std::string_view> {
    return {"<wallpaper_id> [flags...]"};
}

auto InfoOption::execute(
    const std::vector<std::string_view>& arguments,
    const std::unordered_set<sptr<Flag>>& flags
) -> int {
    if(arguments.empty()) {
        logger->logWarning("Wallpaper id expected");
        return 1;
    }

    const auto wallpaper = wallpaperRepository->get(arguments[0]);
    if(!wallpaper) {
        logger->logError(std::format("Wallpaper \"{}\" not found", arguments[0]));
        return 2;
    }

    if(flags.contains(Flags::json)) {
        const auto doc = yyjson_mut_doc_new(nullptr);
        const auto root = wallpaper->yyjson_mut_wallpaper_obj(doc);
        yyjson_mut_doc_set_root(doc, root);

        logger->logInfo(yyjson_mut_write(doc, yyjson::writeNoflag, nullptr));
        yyjson_mut_doc_free(doc);
        return 0;
    }

    logger->logInfo(wallpaper->toString());
    return 0;
}
