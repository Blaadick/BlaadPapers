// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module blaadpapers;

import std;
import :Fetcher;
import :HttpFetcher;
import :HttpClient;
import :Logger;
import :Pointers;
import :Uri;

HttpFetcher::HttpFetcher(sptr<HttpClient> httpClient, sptr<util::Logger> logger) : httpClient(std::move(httpClient)), logger(std::move(logger)) {}

auto HttpFetcher::fetchFile(Uri uri, const std::filesystem::path& destinationDir) -> std::expected<std::filesystem::path, std::string> {
    logger->logInfo(std::format("Downloading from \"{}\"...", uri));
    return httpClient->downloadFile(std::move(uri), destinationDir);
}
