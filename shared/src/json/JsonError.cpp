// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module blaadpapers;

import std;
import :JsonError;

JsonError::JsonError(const std::string& string) : runtime_error(string) {}

JsonError::JsonError(const char* string) : runtime_error(string) {}
