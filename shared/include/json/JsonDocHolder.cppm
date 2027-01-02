// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

export module blaadpapers:JsonDocHolder;

import yyjson;

export class JsonDocHolder final {
public:
    JsonDocHolder(yyjson_doc* doc);

    JsonDocHolder(const JsonDocHolder&) = delete;

    ~JsonDocHolder();

    auto operator=(const JsonDocHolder&) -> JsonDocHolder& = delete;

    operator yyjson_doc*() const;

private:
    yyjson_doc* doc;
};
