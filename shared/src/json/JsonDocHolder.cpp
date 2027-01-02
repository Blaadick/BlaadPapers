// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module blaadpapers;

import yyjson;
import :JsonDocHolder;

JsonDocHolder::JsonDocHolder(yyjson_doc* doc) : doc(doc) {}

JsonDocHolder::~JsonDocHolder() {
    yyjson_doc_free(doc);
}

JsonDocHolder::operator yyjson_doc*() const {
    return doc;
}
