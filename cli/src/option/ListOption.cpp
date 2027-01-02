// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module cli;

import std;
import yyjson;
import :Flag;
import :Flags;
import :ListOption;
import :Option;

ListOption::ListOption(
    sptr<WallpaperRepository> wallpaperRepository,
    sptr<util::Logger> logger
) : Option("Shows list of all available wallpapers"), wallpaperRepository(std::move(wallpaperRepository)), logger(std::move(logger)) {}

auto ListOption::getUsageStrings() const noexcept -> std::vector<std::string_view> {
    return {"[flags...]"};
}

auto ListOption::execute(
    const std::vector<std::string_view>& arguments,
    const std::unordered_set<sptr<Flag>>& flags
) -> int {
    if(wallpaperRepository->count() == 0) {
        logger->logInfo("No wallpapers");
        return 0;
    }

    std::string output;
    if(flags.contains(Flags::json)) {
        const auto doc = yyjson_mut_doc_new(nullptr);
        const auto root = yyjson_mut_arr(doc);

        for(const auto& wallpaper : *wallpaperRepository) {
            const auto wallpaperData = wallpaper->yyjson_mut_wallpaper_obj(doc);
            yyjson_mut_arr_add_val(root, wallpaperData);
        }

        yyjson_mut_doc_set_root(doc, root);

        output = yyjson_mut_write(doc, yyjson::writeNoflag, nullptr);
        yyjson_mut_doc_free(doc);
    } else {
        for(const auto& wallpaper : *wallpaperRepository) {
            output += wallpaper->toString() + '\n';
        }

        output.erase(output.size() - 2);
    }

    logger->logInfo(output);
    return 0;
}
