// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

export module blaadpapers:TagRepository;

import std;
import :Pointers;
import :Wallpaper;

export class TagRepository final {
public:
    auto getTaggedWallpaper(const std::string& tag) const -> std::unordered_set<sptr<Wallpaper>>;

    auto getWallpaperTags(sptr<Wallpaper> wallpaper) const -> std::unordered_set<std::string>;

    void tagWallpaper(sptr<Wallpaper> wallpaper, const std::string& tag);

    void untagWallpaper(sptr<Wallpaper> wallpaper, const std::string& tag);

    void toString() const;

private:
    std::unordered_map<std::string, std::unordered_set<sptr<Wallpaper>>> tagsToWallpapers;
    std::unordered_map<sptr<Wallpaper>, std::unordered_set<std::string>> wallpapersToTags;
};
