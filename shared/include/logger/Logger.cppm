// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

export module blaadpapers:Logger;

import std;

export namespace util {
    class Logger {
    public:
        virtual ~Logger() = default;

        virtual void logInfo(std::string_view message) const noexcept = 0;

        virtual void logWarning(std::string_view message) const noexcept = 0;

        virtual void logError(std::string_view message) const noexcept = 0;
    };
}
