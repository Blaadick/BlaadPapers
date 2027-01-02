// Copyright (C) 2026-2027 Blaadick
// SPDX-License-Identifier: GPL-3.0-or-later

module;

#include <cstdio>

module cli;

import std;
import blaadpapers;
import :CliExecutor;
import :Flag;
import :Flags;
import :Option;

namespace {
    void printOptionHelpMessage(const Option& option, const std::string_view optionName, const util::Logger& logger) {
        logger.logInfo("Description:");
        logger.logInfo(std::format("    {}", option.getDescription()));

        if(!option.getUsageStrings().empty()) {
            logger.logInfo("\nUsage:");
            for(const auto& usageString : option.getUsageStrings()) {
                logger.logInfo(std::format("    blaadpapers {} {}", optionName, usageString));
            }
        }

        if(!option.getFlags().empty()) {
            logger.logInfo("\nFlags:");

            const bool hasFlagWithShortName = std::ranges::any_of(
                option.getFlags(),
                [](const auto& flag) {
                    return flag->shortName.has_value();
                }
            );

            auto maxNameLength = std::ranges::max(
                option.getFlags() | std::views::transform(
                    [](const auto& flag) {
                        return flag->name.length();
                    }
                )
            );
            auto maxNameLengthWithoutShort = maxNameLength;

            if(hasFlagWithShortName) {
                maxNameLengthWithoutShort += 5;
            }

            for(const auto& flag : option.getFlags()) {
                if(flag->shortName.has_value()) {
                    logger.logInfo(std::format("    --{:<{}} (-{})  ->  {}", flag->name, maxNameLength, *flag->shortName, flag->description));
                } else {
                    logger.logInfo(std::format("    --{:<{}}  ->  {}", flag->name, maxNameLengthWithoutShort, flag->description));
                }
            }
        }
    }
}

CliExecutor::CliExecutor(sptr<util::Logger> logger) : logger(std::move(logger)) {}

auto CliExecutor::getOptions() const noexcept -> const std::unordered_map<std::string, uptr<Option>>& {
    return options;
}

void CliExecutor::addHandler(std::string domain, uptr<DeeplinkHandler> handler) noexcept {
    deeplinkHandlers.emplace(std::move(domain), std::move(handler));
}

void CliExecutor::addOption(std::string name, uptr<Option> option, const std::unordered_set<sptr<Flag>>& flags) noexcept {
    option->setFlags(flags);
    options.emplace(std::move(name), std::move(option));
}

auto CliExecutor::execute(int argc, char* argv[]) -> int {
    if(argc < 2) {
        logger->logWarning("Option or link expected");
        return 1;
    }

    std::vector<std::string_view> arguments(argv + 2, argv + argc);
    std::unordered_set<sptr<Flag>> flags;

    for(const auto& argument : arguments) {
        if(Flag::isShortFlag(argument)) {
            for(auto flag : Flags::all) {
                if(!flag->shortName.has_value()) {
                    continue;
                }

                if(argument[1] == flag->shortName) {
                    flags.emplace(flag);
                    break;
                }
            }

            continue;
        }

        if(Flag::isLongFlag(argument)) {
            for(auto flag : Flags::all) {
                if(argument.substr(2) == flag->name) {
                    flags.emplace(flag);
                    break;
                }
            }
        }
    }

    std::erase_if(arguments, Flag::isFlag);

    if(flags.contains(Flags::quiet)) {
        #ifdef _WIN32
        freopen("NUL", "w", stdout);
        freopen("NUL", "w", stderr);
        #else
        freopen("/dev/null", "w", stdout);
        freopen("/dev/null", "w", stderr);
        #endif
    }

    auto uri = Uri::parse(argv[1]);
    if(uri.has_value()) {
        if(uri->getScheme() != "blaadpapers") {
            logger->logWarning("Only blaadpapers links supported");
            return 1;
        }

        auto uriAuthority = uri->getAuthority();
        if(!uriAuthority.has_value()) {
            logger->logWarning("Authority required");
            return 1;
        }

        auto it = deeplinkHandlers.find(std::string(*uriAuthority));
        if(it == deeplinkHandlers.end()) {
            logger->logWarning("Unknown link");
            return 1;
        }

        return it->second->handle(*uri);
    }

    const auto it = options.find(argv[1]);
    if(it == options.end()) {
        logger->logWarning(std::format("Unknown option \"{}\"", argv[1]));
        return 1;
    }

    if(flags.contains(Flags::help)) {
        printOptionHelpMessage(*it->second, it->first, *logger);
        return 0;
    }

    return it->second->execute(arguments, flags);
}
