// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QStringList>

import std;
import blaadpapers;

namespace util {
    inline auto getFormatString(const std::unordered_set<const file::FileType*>& formats) -> QString {
        QStringList extensions;

        for(const auto* format : formats) {
            for(const auto extension : format->extensions) {
                extensions << QString("*%1").arg(QString::fromUtf8(extension));
            }
        }

        return extensions.join(' ');
    }
}
