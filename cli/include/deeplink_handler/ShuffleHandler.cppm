// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

export module cli:ShuffleHandler;

import blaadpapers;
import :DeeplinkHandler;

export class ShuffleHandler final : public DeeplinkHandler {
public:
    explicit ShuffleHandler(sptr<WallpaperRepository> wallpaperRepository);

    auto handle(const Uri& uri) const -> int override;

private:
    sptr<WallpaperRepository> wallpaperRepository;
};
