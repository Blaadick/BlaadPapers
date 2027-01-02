// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "PreviewGenerator.hpp"

import blaadpapers;

class VideoPreviewGenerator final : public PreviewGenerator {
public:
    explicit VideoPreviewGenerator(sptr<ShellExecutor> shellExecutor);

    auto createAndSavePreview(
        const Wallpaper& wallpaper,
        const Size& previewSize,
        const std::filesystem::path& previewPath
    ) const -> std::expected<void, std::string> override;

private:
    sptr<ShellExecutor> shellExecutor;
};
