// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "model/StatusModel.hpp"

import std;
import blaadpapers;

namespace util {
    class GuiLogger final : public Logger {
    public:
        explicit GuiLogger(sptr<StatusModel> statusModel);

        void logInfo(std::string_view message) const noexcept override;

        void logWarning(std::string_view message) const noexcept override;

        void logError(std::string_view message) const noexcept override;

    private:
        sptr<StatusModel> statusModel;
    };
}
