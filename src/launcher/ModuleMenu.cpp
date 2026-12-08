#include "ModuleMenu.hpp"
#include "modules/ModuleRegistry.hpp"
#include "config/ConfigManager.hpp"
#include <pl/ModMenu.hpp>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <string>
#include <string_view>
#include <vector>

static void onModuleToggle(std::string_view module_id, bool enabled) {
    auto* mod = ModuleRegistry::get().find(module_id);
    if (!mod) return;
    mod->setMasterEnabled(enabled);
    bedrocktools::config::ConfigManager::get().save();
}

static void onModuleKeybind(std::string_view module_id, std::string_view key, bool isDown) {
    if (ModuleRegistry::get().keybindBlocked()) return;
    auto* mod = ModuleRegistry::get().find(module_id);
    if (!mod) return;
    mod->onKeybindEvent(std::string(key), isDown);
}

static void onModuleConfigChanged(std::string_view module_id, std::string_view key, std::string_view value) {
    auto* mod = ModuleRegistry::get().find(module_id);
    if (!mod) return;
    if (mod->onMenuConfigChanged(key, value)) {
        bedrocktools::config::ConfigManager::get().save();
        return;
    }

    nlohmann::json j;
    mod->saveConfig(j);

    std::string safeValue(value);
    std::string safeKey(key);
    try {
        if (j.contains(safeKey)) {
            if (j[safeKey].is_boolean()) {
                if (safeValue == "true") j[safeKey] = true;
                else if (safeValue == "false") j[safeKey] = false;
            } else if (j[safeKey].is_number_integer()) {
                char* end = nullptr;
                const long val = std::strtol(safeValue.c_str(), &end, 10);
                if (end != safeValue.c_str() && *end == '\0') j[safeKey] = val;
            } else if (j[safeKey].is_number_float()) {
                char* end = nullptr;
                const float val = std::strtof(safeValue.c_str(), &end);
                if (end != safeValue.c_str() && *end == '\0') j[safeKey] = val;
            } else {
                j[safeKey] = safeValue;
            }
        } else {
            j[safeKey] = safeValue;
        }
    } catch (...) {
        j[safeKey] = safeValue;
    }
    mod->loadConfig(j);
    bedrocktools::config::ConfigManager::get().save();
}

void registerModulesWithLauncher() {
    auto& modules = ModuleRegistry::get().modules();

    for (auto* mod : modules) {
        if (!mod->showInMenu) continue;

        pl::modmenu::ModuleBuilder builder(mod->moduleId, mod->name);
        builder.description(mod->description)
               .defaultEnabled(mod->masterEnabled)
               .hideInHudEditor(mod->hideInHudEditor)
               .onToggle(onModuleToggle)
               .onConfigChanged(onModuleConfigChanged)
               .onKeybind(onModuleKeybind);

        nlohmann::json j;
        mod->saveConfig(j);

        static const char* baseKeys[] = {
            "enabled", "masterEnabled", "keybindActive",
            "shortcutEnabled", "shortcutSize", "shortcutOpacity",
            "lockPosition", "shortcutPosX", "shortcutPosY",
            "isHudModule", "hudPosX", "hudPosY"
        };

        struct TmpConfigEntry {
            std::string key;
            std::string displayName;
            pl::modmenu::ConfigType type;
            std::string default_value;
            std::string min_value;
            std::string max_value;
            std::string depends_on;
        };
        std::vector<TmpConfigEntry> configs;

        for (auto& [k, v] : j.items()) {
            bool isBase = false;
            for (const char* bk : baseKeys) {
                if (k == bk) { isBase = true; break; }
            }
            if (isBase || !mod->showInLegacyMenu(k)) continue;

            std::string displayName;
            std::string sourceKey = k;
            if (sourceKey.size() > 2 && sourceKey[0] == 'm' && sourceKey[1] == '_') {
                sourceKey = sourceKey.substr(2);
            }
            for (size_t i = 0; i < sourceKey.size(); ++i) {
                if (i == 0) {
                    displayName += static_cast<char>(std::toupper(static_cast<unsigned char>(sourceKey[i])));
                } else if (std::isupper(static_cast<unsigned char>(sourceKey[i]))) {
                    displayName += ' ';
                    displayName += sourceKey[i];
                } else if (std::isdigit(static_cast<unsigned char>(sourceKey[i])) && i > 0 &&
                           !std::isdigit(static_cast<unsigned char>(sourceKey[i - 1]))) {
                    displayName += ' ';
                    displayName += sourceKey[i];
                } else if (std::isalpha(static_cast<unsigned char>(sourceKey[i])) && i > 0 &&
                           std::isdigit(static_cast<unsigned char>(sourceKey[i - 1]))) {
                    displayName += static_cast<char>(std::toupper(static_cast<unsigned char>(sourceKey[i])));
                } else {
                    displayName += sourceKey[i];
                }
            }

            TmpConfigEntry entry;
            entry.key = k;
            entry.displayName = displayName;

            if (v.is_boolean()) {
                entry.type = pl::modmenu::ConfigType::Toggle;
                entry.default_value = v.get<bool>() ? "true" : "false";
            } else if (v.is_number_integer()) {
                entry.type = pl::modmenu::ConfigType::SliderInt;
                entry.default_value = std::to_string(v.get<int>());

                std::string kLower = k;
                std::transform(kLower.begin(), kLower.end(), kLower.begin(),
                               [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                if (kLower.find("keybind") != std::string::npos) {
                    entry.type = pl::modmenu::ConfigType::Keybind;
                } else {
                    entry.min_value = "0";
                    entry.max_value = "200";
                }
            } else if (v.is_number_float()) {
                entry.type = pl::modmenu::ConfigType::SliderFloat;
                entry.default_value = std::to_string(v.get<float>());

                std::string kLower = k;
                std::transform(kLower.begin(), kLower.end(), kLower.begin(),
                               [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

                float minVal = 0.0f;
                float maxVal = 100.0f;
                if (kLower.find("opacity") != std::string::npos ||
                    kLower.find("alpha") != std::string::npos) {
                    maxVal = 1.0f;
                } else if (kLower.find("speed") != std::string::npos) {
                    minVal = 0.05f;
                    maxVal = 1.0f;
                } else if (kLower == "linethickness") {
                    minVal = 1.0f;
                    maxVal = 10.0f;
                } else if (kLower.find("thick") != std::string::npos) {
                    maxVal = 20.0f;
                }
                entry.min_value = std::to_string(minVal);
                entry.max_value = std::to_string(maxVal);
            } else if (v.is_string()) {
                std::string str = v.get<std::string>();
                if (str.find(',') != std::string::npos) {
                    entry.type = pl::modmenu::ConfigType::Radio;
                    size_t firstComma = str.find(',');
                    entry.default_value = str.substr(0, firstComma);
                    entry.min_value = str.substr(firstComma + 1);
                } else if (!str.empty() && str[0] == '#') {
                    entry.type = pl::modmenu::ConfigType::Color;
                    entry.default_value = str;
                } else {
                    entry.type = pl::modmenu::ConfigType::Text;
                    entry.default_value = str;
                }
            } else {
                continue;
            }
            configs.push_back(entry);
        }

        for (auto& entry : configs) {
            if (entry.type != pl::modmenu::ConfigType::Toggle) {
                std::string bestParent;
                for (const auto& candidate : configs) {
                    if (candidate.type == pl::modmenu::ConfigType::Toggle &&
                        entry.key.length() > candidate.key.length() &&
                        entry.key.compare(0, candidate.key.length(), candidate.key) == 0 &&
                        candidate.key.length() > bestParent.length()) {
                        bestParent = candidate.key;
                    }
                }
                if (!bestParent.empty()) entry.depends_on = bestParent;
            }
            builder.config(entry.key, entry.displayName, entry.type,
                           entry.default_value, entry.min_value, entry.max_value, entry.depends_on);
        }

        if (builder.registerModule()) mod->onMenuRegistered();
    }
}
