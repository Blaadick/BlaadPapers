// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module cli;

import std;
import blaadpapers;
import :ApplyHandler;

ApplyHandler::ApplyHandler(
    sptr<WallpaperRepository> wallpaperRepository
) : wallpaperRepository(std::move(wallpaperRepository)) {}

auto ApplyHandler::handle(const Uri& uri) const -> int {
    auto path = uri.getPath();
    if(!path.has_value()) {
        return 1;
    }

    auto wallpaperId = percentDecode(path->subview(1));
    if(wallpaperRepository->apply(wallpaperId)) {
        return 0;
    }

    return 1;
}
