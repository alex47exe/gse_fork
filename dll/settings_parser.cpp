/* Copyright (C) 2019 Mr Goldberg
   This file is part of the Goldberg Emulator

   The Goldberg Emulator is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 3 of the License, or (at your option) any later version.

   The Goldberg Emulator is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Lesser General Public License for more details.

   You should have received a copy of the GNU Lesser General Public
   License along with the Goldberg Emulator; if not, see
   <http://www.gnu.org/licenses/>.  */

#define SI_CONVERT_GENERIC
#define SI_SUPPORT_IOSTREAMS
#define SI_NO_MBCS
#include "simpleini/SimpleIni.h"

#include "dll/settings_parser.h"
#include "dll/settings_parser_ufs.h"
#include "dll/base64.h"


constexpr const static char config_ini_app[]     = "configs.app.ini";
constexpr const static char config_ini_main[]    = "configs.main.ini";
constexpr const static char config_ini_overlay[] = "configs.overlay.ini";
constexpr const static char config_ini_user[]    = "configs.user.ini";

static CSimpleIniA ini{};
typedef struct IniValue {
    enum class Type {
        STR,
        BOOL,
        DOUBLE,
        LONG,
    };

    explicit IniValue(const char *new_val): type(Type::STR),     val_str(new_val) {}
    explicit IniValue(bool new_val):        type(Type::BOOL),    val_bool(new_val) {}
    explicit IniValue(double new_val):      type(Type::DOUBLE),  val_double(new_val) {}
    explicit IniValue(long new_val):        type(Type::LONG),    val_long(new_val) {}

    Type type;
    union {
        const char *val_str;
        bool val_bool;
        double val_double;
        long val_long;

    };
} IniValue;

static void save_global_ini_value(class Local_Storage *local_storage, const char *filename, const char *section, const char *key, IniValue val, const char *comment = nullptr) {
    CSimpleIniA new_ini{};
    new_ini.SetUnicode();
    new_ini.SetSpaces(false);

    auto sz = local_storage->data_settings_size(filename);
    if (sz > 0) {
        std::vector<char> ini_file_data(sz);
        auto read = local_storage->get_data_settings(filename, &ini_file_data[0], static_cast<unsigned int>(ini_file_data.size()));
        if (read == sz) {
            new_ini.LoadData(&ini_file_data[0], ini_file_data.size());
        }
    }

    std::string comment_str{};
    if (comment && comment[0]) {
        comment_str.append("# ").append(comment);
        comment = comment_str.c_str();
    }
    
    switch (val.type)
    {
    case IniValue::Type::STR:
        new_ini.SetValue(section, key, val.val_str, comment);
    break;
    
    case IniValue::Type::BOOL:
        new_ini.SetBoolValue(section, key, val.val_bool, comment);
    break;

    case IniValue::Type::DOUBLE:
        new_ini.SetDoubleValue(section, key, val.val_double, comment);
    break;

    case IniValue::Type::LONG:
        new_ini.SetLongValue(section, key, val.val_long, comment);
    break;

    default: break;
    }

    std::string ini_buff{};
    if (new_ini.Save(ini_buff, false) == SI_OK) {
        local_storage->store_data_settings(filename, &ini_buff[0], static_cast<unsigned int>(ini_buff.size()));
    }
    
}

static void merge_ini(const CSimpleIniA &new_ini, bool overwrite = false) {
    std::list<CSimpleIniA::Entry> sections{};
    new_ini.GetAllSections(sections);
    for (auto const &sec : sections) {
        std::list<CSimpleIniA::Entry> keys{};
        new_ini.GetAllKeys(sec.pItem, keys);
        for (auto const &key : keys) {
            // only add the key if it didn't exist already
            if (!ini.KeyExists(sec.pItem, key.pItem) || overwrite) {
                std::list<CSimpleIniA::Entry> vals{};
                new_ini.GetAllValues(sec.pItem, key.pItem, vals);
                for (const auto &val : vals) {
                    ini.SetValue(sec.pItem, key.pItem, val.pItem);
                }
            }
        }
    }
}


Overlay_Appearance::NotificationPosition Overlay_Appearance::translate_notification_position(const std::string &str)
{
    if (str == "top_left") return NotificationPosition::top_left;
    else if (str == "top_center") return NotificationPosition::top_center;
    else if (str == "top_right") return NotificationPosition::top_right;
    else if (str == "bot_left") return NotificationPosition::bot_left;
    else if (str == "bot_center") return NotificationPosition::bot_center;
    else if (str == "bot_right") return NotificationPosition::bot_right;

    PRINT_DEBUG("Invalid position '%s'", str.c_str());
    return default_pos;
}


// custom_broadcasts.txt
static void load_custom_broadcasts(const std::string &base_path, std::set<IP_PORT> &custom_broadcasts)
{
    const std::string broadcasts_filepath(base_path + "custom_broadcasts.txt");
    std::ifstream broadcasts_file(std::filesystem::u8path(broadcasts_filepath));
    if (broadcasts_file.is_open()) {
        common_helpers::consume_bom(broadcasts_file);
        PRINT_DEBUG("loading broadcasts file '%s'", broadcasts_filepath.c_str());
        std::string line{};
        while (std::getline(broadcasts_file, line)) {
            if (line.length() <= 0) continue;

            std::set<IP_PORT> ips = Networking::resolve_ip(line);
            custom_broadcasts.insert(ips.begin(), ips.end());
            PRINT_DEBUG("added ip/port to broadcast list '%s'", line.c_str());
        }
    }
}

// subscribed_groups_clans.txt
static void load_subscribed_groups_clans(const std::string &base_path, Settings *settings_client, Settings *settings_server)
{
    const std::string clans_filepath(base_path + "subscribed_groups_clans.txt");
    std::ifstream clans_file(std::filesystem::u8path(clans_filepath));
    if (clans_file.is_open()) {
        common_helpers::consume_bom(clans_file);
        PRINT_DEBUG("loading group clans file '%s'", clans_filepath.c_str());
        std::string line{};
        while (std::getline(clans_file, line)) {
            if (line.length() <= 0) continue;

            std::size_t seperator1 = line.find("\t\t");
            std::size_t seperator2 = line.rfind("\t\t");
            std::string clan_id;
            std::string clan_name;
            std::string clan_tag;
            if ((seperator1 != std::string::npos) && (seperator2 != std::string::npos)) {
                clan_id = line.substr(0, seperator1);
                clan_name = line.substr(seperator1+2, seperator2-2);
                clan_tag = line.substr(seperator2+2);

                // fix persistant tabbing problem for clan name
                std::size_t seperator3 = clan_name.find("\t");
                std::string clan_name_fix = clan_name.substr(0, seperator3);
                clan_name = clan_name_fix;
            }

            Group_Clans nclan;
            nclan.id = CSteamID( std::stoull(clan_id.c_str(), NULL, 0) );
            nclan.name = clan_name;
            nclan.tag = clan_tag;

            try {
                settings_client->subscribed_groups_clans.push_back(nclan);
                settings_server->subscribed_groups_clans.push_back(nclan);
                PRINT_DEBUG("Added clan %s", clan_name.c_str());
            } catch (...) {}
        }
    }
}

// overlay::hotkeys
static void parse_overlay_hotkeys(class Settings *settings_client, class Settings *settings_server)
{
    // avoid including overlay header here, just save the strings and let the overlay class translate them
    auto combo_str = ini.GetValue("overlay::hotkeys", "key_combo");
    if (combo_str && combo_str[0]) {
        auto combo = common_helpers::str_split(combo_str, "+");
        std::for_each(combo.begin(), combo.end(),
            [](std::string &item){ item = common_helpers::str_strip(item); }
        );
        combo.erase(
            std::remove_if(
                combo.begin(), combo.end(),
                [](const std::string& item) { return item.empty(); }
            ),
            combo.end()
        );
        settings_client->overlay_toggle_keys = combo;
        settings_server->overlay_toggle_keys = combo;
    }

    auto screenshot_str = ini.GetValue("overlay::hotkeys", "screenshot_combo", "f12");
    if (screenshot_str && screenshot_str[0]) {
        auto combo = common_helpers::str_split(screenshot_str, "+");
        std::for_each(combo.begin(), combo.end(),
            [](std::string &item){ item = common_helpers::str_strip(item); }
        );
        combo.erase(
            std::remove_if(
                combo.begin(), combo.end(),
                [](const std::string& item) { return item.empty(); }
            ),
            combo.end()
        );
        settings_client->overlay_screenshot_keys = combo;
        settings_server->overlay_screenshot_keys = combo;
    }
}

// overlay::appearance
static void load_overlay_appearance(class Settings *settings_client, class Settings *settings_server, class Local_Storage *local_storage)
{
    std::list<CSimpleIniA::Entry> names{};
    if (!ini.GetAllKeys("overlay::appearance", names) || names.empty()) return;

    for (const auto &name_ent : names) {
        auto val_ptr = ini.GetValue("overlay::appearance", name_ent.pItem);
        if (!val_ptr || !val_ptr[0]) continue;

        std::string name(name_ent.pItem);
        std::string value(val_ptr);
        PRINT_DEBUG("  Overlay appearance line '%s'='%s'", name.c_str(), value.c_str());
        try {
            if (name.compare("Font_Override") == 0) {
                value = common_helpers::string_strip(value);
                // first try the local settings folder
                std::string nfont_override(common_helpers::to_absolute(value, Local_Storage::get_game_settings_path() + "fonts"));
                if (!common_helpers::file_exist(nfont_override)) {
                    nfont_override.clear();
                }

                // then try the global settings folder
                if (nfont_override.empty()) {
                    nfont_override = common_helpers::to_absolute(value, local_storage->get_global_settings_path() + "fonts");
                    if (!common_helpers::file_exist(nfont_override)) {
                        nfont_override.clear();
                    }
                }

                if (nfont_override.size()) {
                    settings_client->overlay_appearance.font_override = nfont_override;
                    settings_server->overlay_appearance.font_override = nfont_override;
                    PRINT_DEBUG("  loaded font '%s'", nfont_override.c_str());
                } else {
                    PRINT_DEBUG("  ERROR font file '%s' doesn't exist and will be ignored", value.c_str());
                }
            } else if (name.compare("Font_Override_Achievement_Title") == 0) {
                value = common_helpers::string_strip(value);
                std::string nfont_override(common_helpers::to_absolute(value, Local_Storage::get_game_settings_path() + "fonts"));
                if (!common_helpers::file_exist(nfont_override)) {
                    nfont_override.clear();
                }
                if (nfont_override.empty()) {
                    nfont_override = common_helpers::to_absolute(value, local_storage->get_global_settings_path() + "fonts");
                    if (!common_helpers::file_exist(nfont_override)) {
                        nfont_override.clear();
                    }
                }
                if (nfont_override.size()) {
                    settings_client->overlay_appearance.font_override_ach_title = nfont_override;
                    settings_server->overlay_appearance.font_override_ach_title = nfont_override;
                    PRINT_DEBUG("  loaded font '%s'", nfont_override.c_str());
                } else {
                    PRINT_DEBUG("  ERROR font file '%s' doesn't exist and will be ignored", value.c_str());
                }
            } else if (name.compare("Font_Override_Achievement_Description") == 0) {
                value = common_helpers::string_strip(value);
                std::string nfont_override(common_helpers::to_absolute(value, Local_Storage::get_game_settings_path() + "fonts"));
                if (!common_helpers::file_exist(nfont_override)) {
                    nfont_override.clear();
                }
                if (nfont_override.empty()) {
                    nfont_override = common_helpers::to_absolute(value, local_storage->get_global_settings_path() + "fonts");
                    if (!common_helpers::file_exist(nfont_override)) {
                        nfont_override.clear();
                    }
                }
                if (nfont_override.size()) {
                    settings_client->overlay_appearance.font_override_ach_desc = nfont_override;
                    settings_server->overlay_appearance.font_override_ach_desc = nfont_override;
                    PRINT_DEBUG("  loaded font '%s'", nfont_override.c_str());
                } else {
                    PRINT_DEBUG("  ERROR font file '%s' doesn't exist and will be ignored", value.c_str());
                }
            } else if (name.compare("Font_Size") == 0) {
                float nfont_size = std::stof(value, NULL);
                settings_client->overlay_appearance.font_size = nfont_size;
                settings_server->overlay_appearance.font_size = nfont_size;
            } else if (name.compare("Font_Size_FPS") == 0) {
                float nfont_size = std::stof(value, NULL);
                settings_client->overlay_appearance.font_size_fps = nfont_size;
                settings_server->overlay_appearance.font_size_fps = nfont_size;
            } else if (name.compare("Font_Size_Achievement_Title") == 0) {
                float nfont_size = std::stof(value, NULL);
                settings_client->overlay_appearance.font_size_ach_title = nfont_size;
                settings_server->overlay_appearance.font_size_ach_title = nfont_size;
            } else if (name.compare("Font_Size_Achievement_Description") == 0) {
                float nfont_size = std::stof(value, NULL);
                settings_client->overlay_appearance.font_size_ach_desc = nfont_size;
                settings_server->overlay_appearance.font_size_ach_desc = nfont_size;
            } else if (name.compare("Font_Achievement_Title_Bold") == 0) {
                bool bold = (std::stol(value, NULL) != 0);
                settings_client->overlay_appearance.font_ach_title_bold = bold;
                settings_server->overlay_appearance.font_ach_title_bold = bold;
            } else if (name.compare("UI_Scale") == 0) {
                auto scale_str = common_helpers::string_strip(value);
                float ui_scale = settings_client->overlay_appearance.ui_scale;
                bool valid = false;
                if (common_helpers::str_cmp_insensitive(scale_str, "auto")) {
                    ui_scale = 0.0f;
                    valid = true;
                } else if (common_helpers::str_cmp_insensitive(scale_str, "off")
                        || common_helpers::str_cmp_insensitive(scale_str, "disabled")
                        || common_helpers::str_cmp_insensitive(scale_str, "none")) {
                    ui_scale = 1.0f;
                    valid = true;
                } else {
                    try {
                        float parsed = std::stof(scale_str, NULL);
                        if (parsed > 0.0f) {
                            ui_scale = parsed;
                            valid = true;
                        }
                    } catch (...) {}
                }
                if (valid) {
                    settings_client->overlay_appearance.ui_scale = ui_scale;
                    settings_server->overlay_appearance.ui_scale = ui_scale;
                } else {
                    PRINT_DEBUG("  ERROR invalid UI_Scale value '%s', expected auto, off or a positive number", scale_str.c_str());
                }
            } else if (name.compare("Icon_Size") == 0) {
                float nicon_size = std::stof(value, NULL);
                settings_client->overlay_appearance.icon_size = nicon_size;
                settings_server->overlay_appearance.icon_size = nicon_size;
            } else if (name.compare("Font_Glyph_Extra_Spacing_x") == 0) {
                float size = std::stof(value, NULL);
                settings_client->overlay_appearance.font_glyph_extra_spacing_x = size;
                settings_server->overlay_appearance.font_glyph_extra_spacing_x = size;
            } else if (name.compare("Font_Glyph_Extra_Spacing_y") == 0) {
                float size = std::stof(value, NULL);
                settings_client->overlay_appearance.font_glyph_extra_spacing_y = size;
                settings_server->overlay_appearance.font_glyph_extra_spacing_y = size;
            } else if (name.compare("Notification_R") == 0) {
                float nnotification_r = std::stof(value, NULL);
                settings_client->overlay_appearance.notification_r = nnotification_r;
                settings_server->overlay_appearance.notification_r = nnotification_r;
            } else if (name.compare("Notification_G") == 0) {
                float nnotification_g = std::stof(value, NULL);
                settings_client->overlay_appearance.notification_g = nnotification_g;
                settings_server->overlay_appearance.notification_g = nnotification_g;
            } else if (name.compare("Notification_B") == 0) {
                float nnotification_b = std::stof(value, NULL);
                settings_client->overlay_appearance.notification_b = nnotification_b;
                settings_server->overlay_appearance.notification_b = nnotification_b;
            } else if (name.compare("Notification_A") == 0) {
                float nnotification_a = std::stof(value, NULL);
                settings_client->overlay_appearance.notification_a = nnotification_a;
                settings_server->overlay_appearance.notification_a = nnotification_a;
            } else if (name.compare("Notification_Rounding") == 0) {
                float nnotification_rounding = std::stof(value, NULL);
                settings_client->overlay_appearance.notification_rounding = nnotification_rounding;
                settings_server->overlay_appearance.notification_rounding = nnotification_rounding;
            } else if (name.compare("Notification_Margin_x") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.notification_margin_x = val;
                settings_server->overlay_appearance.notification_margin_x = val;
            } else if (name.compare("Notification_Margin_y") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.notification_margin_y = val;
                settings_server->overlay_appearance.notification_margin_y = val;
            } else if (name.compare("Notification_Animation") == 0) {
                uint32 nnotification_animation = (uint32)(std::stof(value, NULL) * 1000.0f); // convert sec to milli
                settings_client->overlay_appearance.notification_animation = nnotification_animation;
                settings_server->overlay_appearance.notification_animation = nnotification_animation;
            } else if (name.compare("Notification_Duration_Progress") == 0) {
                uint32 time = (uint32)(std::stof(value, NULL) * 1000.0f); // convert sec to milli
                settings_client->overlay_appearance.notification_duration_progress = time;
                settings_server->overlay_appearance.notification_duration_progress = time;
            } else if (name.compare("Notification_Duration_Achievement") == 0) {
                uint32 time = (uint32)(std::stof(value, NULL) * 1000.0f); // convert sec to milli
                settings_client->overlay_appearance.notification_duration_achievement = time;
                settings_server->overlay_appearance.notification_duration_achievement = time;
            } else if (name.compare("Notification_Duration_Invitation") == 0) {
                uint32 time = (uint32)(std::stof(value, NULL) * 1000.0f); // convert sec to milli
                settings_client->overlay_appearance.notification_duration_invitation = time;
                settings_server->overlay_appearance.notification_duration_invitation = time;
            } else if (name.compare("Notification_Duration_Chat") == 0) {
                uint32 time = (uint32)(std::stof(value, NULL) * 1000.0f); // convert sec to milli
                settings_client->overlay_appearance.notification_duration_chat = time;
                settings_server->overlay_appearance.notification_duration_chat = time;
            } else if (name.compare("Notification_Duration_Screenshot") == 0) {
                uint32 time = (uint32)(std::stof(value, NULL) * 1000.0f); // convert sec to milli
                settings_client->overlay_appearance.notification_duration_screenshot = time;
                settings_server->overlay_appearance.notification_duration_screenshot = time;
            } else if (name.compare("Achievement_Unlock_Datetime_Format") == 0) {
                settings_client->overlay_appearance.ach_unlock_datetime_format = value;
                settings_server->overlay_appearance.ach_unlock_datetime_format = value;
                } else if (name.compare("Screenshot_Datetime_Format") == 0) {
                settings_client->overlay_appearance.screenshot_datetime_format = value;
                settings_server->overlay_appearance.screenshot_datetime_format = value;
            } else if (name.compare("Show_Notification_History") == 0) {
                bool show = (std::stol(value, NULL) != 0);
                settings_client->overlay_appearance.show_notification_history = show;
                settings_server->overlay_appearance.show_notification_history = show;
            } else if (name.compare("Show_Achievement_List") == 0) {
                bool show = (std::stol(value, NULL) != 0);
                settings_client->overlay_appearance.show_achievement_list = show;
                settings_server->overlay_appearance.show_achievement_list = show;
            } else if (name.compare("Unlocked_Expanded") == 0) {
                bool expand = (std::stol(value, NULL) != 0);
                settings_client->overlay_appearance.unlocked_expanded = expand;
                settings_server->overlay_appearance.unlocked_expanded = expand;
            } else if (name.compare("Locked_Expanded") == 0) {
                bool expand = (std::stol(value, NULL) != 0);
                settings_client->overlay_appearance.locked_expanded = expand;
                settings_server->overlay_appearance.locked_expanded = expand;
            } else if (name.compare("Show_Playtime_In_User_Info") == 0) {
                bool show = (std::stol(value, NULL) != 0);
                settings_client->overlay_appearance.show_playtime_in_user_info = show;
                settings_server->overlay_appearance.show_playtime_in_user_info = show;
            } else if (name.compare("Achievement_Notification_Delay") == 0) {
                float delay_sec = std::stof(value, NULL);
                settings_client->achievement_notification_delay_ms = static_cast<int>(delay_sec * 1000.0f);
                settings_server->achievement_notification_delay_ms = static_cast<int>(delay_sec * 1000.0f);
            } else if (name.compare("Background_R") == 0) {
                float nbackground_r = std::stof(value, NULL);
                settings_client->overlay_appearance.background_r = nbackground_r;
                settings_server->overlay_appearance.background_r = nbackground_r;
            } else if (name.compare("Background_G") == 0) {
                float nbackground_g = std::stof(value, NULL);
                settings_client->overlay_appearance.background_g = nbackground_g;
                settings_server->overlay_appearance.background_g = nbackground_g;
            } else if (name.compare("Background_B") == 0) {
                float nbackground_b = std::stof(value, NULL);
                settings_client->overlay_appearance.background_b = nbackground_b;
                settings_server->overlay_appearance.background_b = nbackground_b;
            } else if (name.compare("Background_A") == 0) {
                float nbackground_a = std::stof(value, NULL);
                settings_client->overlay_appearance.background_a = nbackground_a;
                settings_server->overlay_appearance.background_a = nbackground_a;
            } else if (name.compare("Element_R") == 0) {
                float nelement_r = std::stof(value, NULL);
                settings_client->overlay_appearance.element_r = nelement_r;
                settings_server->overlay_appearance.element_r = nelement_r;
            } else if (name.compare("Element_G") == 0) {
                float nelement_g = std::stof(value, NULL);
                settings_client->overlay_appearance.element_g = nelement_g;
                settings_server->overlay_appearance.element_g = nelement_g;
            } else if (name.compare("Element_B") == 0) {
                float nelement_b = std::stof(value, NULL);
                settings_client->overlay_appearance.element_b = nelement_b;
                settings_server->overlay_appearance.element_b = nelement_b;
            } else if (name.compare("Element_A") == 0) {
                float nelement_a = std::stof(value, NULL);
                settings_client->overlay_appearance.element_a = nelement_a;
                settings_server->overlay_appearance.element_a = nelement_a;
            } else if (name.compare("ElementHovered_R") == 0) {
                float nelement_hovered_r = std::stof(value, NULL);
                settings_client->overlay_appearance.element_hovered_r = nelement_hovered_r;
                settings_server->overlay_appearance.element_hovered_r = nelement_hovered_r;
            } else if (name.compare("ElementHovered_G") == 0) {
                float nelement_hovered_g = std::stof(value, NULL);
                settings_client->overlay_appearance.element_hovered_g = nelement_hovered_g;
                settings_server->overlay_appearance.element_hovered_g = nelement_hovered_g;
            } else if (name.compare("ElementHovered_B") == 0) {
                float nelement_hovered_b = std::stof(value, NULL);
                settings_client->overlay_appearance.element_hovered_b = nelement_hovered_b;
                settings_server->overlay_appearance.element_hovered_b = nelement_hovered_b;
            } else if (name.compare("ElementHovered_A") == 0) {
                float nelement_hovered_a = std::stof(value, NULL);
                settings_client->overlay_appearance.element_hovered_a = nelement_hovered_a;
                settings_server->overlay_appearance.element_hovered_a = nelement_hovered_a;
            } else if (name.compare("ElementActive_R") == 0) {
                float nelement_active_r = std::stof(value, NULL);
                settings_client->overlay_appearance.element_active_r = nelement_active_r;
                settings_server->overlay_appearance.element_active_r = nelement_active_r;
            } else if (name.compare("ElementActive_G") == 0) {
                float nelement_active_g = std::stof(value, NULL);
                settings_client->overlay_appearance.element_active_g = nelement_active_g;
                settings_server->overlay_appearance.element_active_g = nelement_active_g;
            } else if (name.compare("ElementActive_B") == 0) {
                float nelement_active_b = std::stof(value, NULL);
                settings_client->overlay_appearance.element_active_b = nelement_active_b;
                settings_server->overlay_appearance.element_active_b = nelement_active_b;
            } else if (name.compare("ElementActive_A") == 0) {
                float nelement_active_a = std::stof(value, NULL);
                settings_client->overlay_appearance.element_active_a = nelement_active_a;
                settings_server->overlay_appearance.element_active_a = nelement_active_a;
            } else if (name.compare("PosAchievement") == 0) {
                auto pos = Overlay_Appearance::translate_notification_position(value);
                settings_client->overlay_appearance.ach_earned_pos = pos;
                settings_server->overlay_appearance.ach_earned_pos = pos;
            } else if (name.compare("PosInvitation") == 0) {
                auto pos = Overlay_Appearance::translate_notification_position(value);
                settings_client->overlay_appearance.invite_pos = pos;
                settings_server->overlay_appearance.invite_pos = pos;
            } else if (name.compare("PosChatMsg") == 0) {
                auto pos = Overlay_Appearance::translate_notification_position(value);
                settings_client->overlay_appearance.chat_msg_pos = pos;
                settings_server->overlay_appearance.chat_msg_pos = pos;
            // >>> FPS background
            } else if (name.compare("Stats_Background_R") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.stats_background_r = val;
                settings_server->overlay_appearance.stats_background_r = val;
            } else if (name.compare("Stats_Background_G") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.stats_background_g = val;
                settings_server->overlay_appearance.stats_background_g = val;
            } else if (name.compare("Stats_Background_B") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.stats_background_b = val;
                settings_server->overlay_appearance.stats_background_b = val;
            } else if (name.compare("Stats_Background_A") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.stats_background_a = val;
                settings_server->overlay_appearance.stats_background_a = val;
            // FPS background END <<<
            // >>> FPS text color
            } else if (name.compare("Stats_Text_R") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.stats_text_r = val;
                settings_server->overlay_appearance.stats_text_r = val;
            } else if (name.compare("Stats_Text_G") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.stats_text_g = val;
                settings_server->overlay_appearance.stats_text_g = val;
            } else if (name.compare("Stats_Text_B") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.stats_text_b = val;
                settings_server->overlay_appearance.stats_text_b = val;
            } else if (name.compare("Stats_Text_A") == 0) {
                float val = std::stof(value, NULL);
                settings_client->overlay_appearance.stats_text_a = val;
                settings_server->overlay_appearance.stats_text_a = val;
            // FPS text color END <<<
            // >>> Image gamma correction
            } else if (name.compare("Image_Gamma") == 0) {
                using SrgbDecode = Overlay_Appearance::SrgbDecode;
                SrgbDecode mode = SrgbDecode::Auto;
                if (value == "on")   mode = SrgbDecode::On;
                else if (value == "off") mode = SrgbDecode::Off;
                settings_client->overlay_appearance.image_gamma = mode;
                settings_server->overlay_appearance.image_gamma = mode;
            // Image gamma correction END <<<
            // >>> Swapchain colour-space override
            } else if (name.compare("Swapchain_Override") == 0) {
                using SO = Overlay_Appearance::SwapchainOverride;
                SO mode = SO::Auto;
                if      (value == "linear_hdr") mode = SO::LinearHDR;
                else if (value == "hdr10_pq")   mode = SO::HDR10PQ;
                else if (value == "srgb_rtv")   mode = SO::SrgbRTV;
                else if (value == "sdr")        mode = SO::SDR;
                else if (value == "hlg")        mode = SO::HLG;
                settings_client->overlay_appearance.swapchain_override = mode;
                settings_server->overlay_appearance.swapchain_override = mode;
            // Swapchain colour-space override END <<<
            } else if (name.compare("SDR_White_Nits") == 0) {
                int val = std::stoi(value);
                if (val < 0) val = 0;
                else if (val > 0 && val < 80) val = 80;
                else if (val > 1000) val = 1000;
                settings_client->overlay_appearance.sdr_white_nits = val;
                settings_server->overlay_appearance.sdr_white_nits = val;
            } else if (name.compare("HLG_Peak_Nits") == 0) {
                int val = std::stoi(value);
                if (val < 400) val = 400;
                else if (val > 10000) val = 10000;
                settings_client->overlay_appearance.hlg_peak_nits = val;
                settings_server->overlay_appearance.hlg_peak_nits = val;
            // >>> Image colour adjustments (brightness, contrast, gamma)
            } else if (name.compare("Image_Brightness") == 0) {
                float val = std::stof(value);
                if (val < 0.1f) val = 0.1f; else if (val > 4.0f) val = 4.0f;
                settings_client->overlay_appearance.image_brightness = val;
                settings_server->overlay_appearance.image_brightness = val;
            } else if (name.compare("Image_Contrast") == 0) {
                float val = std::stof(value);
                if (val < 0.1f) val = 0.1f; else if (val > 4.0f) val = 4.0f;
                settings_client->overlay_appearance.image_contrast = val;
                settings_server->overlay_appearance.image_contrast = val;
            } else if (name.compare("Image_Gamma_Adjust") == 0) {
                float val = std::stof(value);
                if (val < 0.1f) val = 0.1f; else if (val > 4.0f) val = 4.0f;
                settings_client->overlay_appearance.image_gamma_adjust = val;
                settings_server->overlay_appearance.image_gamma_adjust = val;
            // Image colour adjustments END <<<
            // >>> FPS position
            } else if (name.compare("Stats_Pos_x") == 0) {
                auto pos = std::stof(value);
                if (pos < 0) {
                    pos = 0;
                } else if (pos > 1.0f) {
                    pos = 1.0f;
                }
                settings_client->overlay_stats_pos_x = pos;
                settings_server->overlay_stats_pos_x = pos;
            } else if (name.compare("Stats_Pos_y") == 0) {
                auto pos = std::stof(value);
                if (pos < 0) {
                    pos = 0;
                } else if (pos > 1.0f) {
                    pos = 1.0f;
                }
                settings_client->overlay_stats_pos_y = pos;
                settings_server->overlay_stats_pos_y = pos;
            // FPS position END <<<
            } else {
                PRINT_DEBUG("unknown overlay appearance setting");
            }

        } catch (...) { }
    }
}

template<typename Out>
static void split_string(const std::string &s, char delim, Out result) {
    std::stringstream ss(s);
    std::string item{};
    while (std::getline(ss, item, delim)) {
        *(result++) = item;
    }
}

// folder "controller"
static void load_gamecontroller_settings(Settings *settings)
{
    std::string path = Local_Storage::get_game_settings_path() + "controller";
    std::vector<std::string> paths = Local_Storage::get_filenames_path(path);

    for (auto & p: paths) {
        size_t length = p.length();
        if (length < 4) continue;
        if ( std::toupper(p.back()) != 'T') continue;
        if ( std::toupper(p[length - 2]) != 'X') continue;
        if ( std::toupper(p[length - 3]) != 'T') continue;
        if (p[length - 4] != '.') continue;

        PRINT_DEBUG("controller config %s", p.c_str());
        std::string action_set_name = p.substr(0, length - 4);
        std::transform(action_set_name.begin(), action_set_name.end(), action_set_name.begin(),[](unsigned char c){ return std::toupper(c); });

        std::string controller_config_path = path + PATH_SEPARATOR + p;
        std::ifstream input( std::filesystem::u8path(controller_config_path) );
        if (input.is_open()) {
            common_helpers::consume_bom(input);
            std::map<std::string, std::pair<std::set<std::string>, std::string>> button_pairs;

            for( std::string line; getline( input, line ); ) {
                if (!line.empty() && line[line.length()-1] == '\n') {
                    line.pop_back();
                }

                if (!line.empty() && line[line.length()-1] == '\r') {
                    line.pop_back();
                }

                std::string action_name;
                std::string button_name;
                std::string source_mode;

                std::size_t deliminator = line.find("=");
                if (deliminator != 0 && deliminator != std::string::npos && deliminator != line.size()) {
                    action_name = line.substr(0, deliminator);
                    std::size_t deliminator2 = line.find("=", deliminator + 1);

                    if (deliminator2 != std::string::npos && deliminator2 != line.size()) {
                        button_name = line.substr(deliminator + 1, deliminator2 - (deliminator + 1));
                        source_mode = line.substr(deliminator2 + 1);
                    } else {
                        button_name = line.substr(deliminator + 1);
                        source_mode = "";
                    }
                }

                std::transform(action_name.begin(), action_name.end(), action_name.begin(),[](unsigned char c){ return std::toupper(c); });
                std::transform(button_name.begin(), button_name.end(), button_name.begin(),[](unsigned char c){ return std::toupper(c); });
                std::pair<std::set<std::string>, std::string> button_config = {{}, source_mode};
                split_string(button_name, ',', std::inserter(button_config.first, button_config.first.begin()));
                button_pairs[action_name] = button_config;
                PRINT_DEBUG("Added %s %s %s", action_name.c_str(), button_name.c_str(), source_mode.c_str());
            }

            settings->controller_settings.action_sets[action_set_name] = button_pairs;
            PRINT_DEBUG("Added %zu action names to %s", button_pairs.size(), action_set_name.c_str());
        }
    }

    settings->glyphs_directory = path + (PATH_SEPARATOR "glyphs" PATH_SEPARATOR);
}

// controller
static void parse_controller_config(class Settings *settings_client)
{
    std::string type(common_helpers::to_upper(common_helpers::string_strip(ini.GetValue("app::controller", "type", ""))));
    settings_client->controller_settings.controller_type_override = type;
    PRINT_DEBUG("Setting Controller type override to: '%s'", type.c_str());
    
    bool enabled = ini.GetBoolValue("app::controller", "steam_input", false);
    settings_client->controller_settings.enabled = enabled;
    if (enabled) {
        PRINT_DEBUG("Enable SteamInput");
    }
    else {
        PRINT_DEBUG("Disable SteamInput");
    }
}

// steam_appid.txt
static uint32 parse_steam_app_id(const std::string &program_path)
{
    uint32 appid = 0;

    // try env vars
    std::string str_appid = get_env_variable("SteamAppId");
    std::string str_gameid = get_env_variable("SteamGameId");
    std::string str_overlay_gameid = get_env_variable("SteamOverlayGameId");

    PRINT_DEBUG("str_appid %s str_gameid: %s str_overlay_gameid: %s", str_appid.c_str(), str_gameid.c_str(), str_overlay_gameid.c_str());
    uint32 appid_env = 0;
    uint32 gameid_env = 0;
    uint32 overlay_gameid = 0;

    if (str_appid.size() > 0) {
        try {
            appid_env = std::stoul(str_appid);
        } catch (...) {
            appid_env = 0;
        }
    }

    if (str_gameid.size() > 0) {
        try {
            gameid_env = std::stoul(str_gameid);
        } catch (...) {
            gameid_env = 0;
        }
    }

    if (str_overlay_gameid.size() > 0) {
        try {
            overlay_gameid = std::stoul(str_overlay_gameid);
        } catch (...) {
            overlay_gameid = 0;
        }
    }

    PRINT_DEBUG("appid_env %u gameid_env: %u overlay_gameid: %u", appid_env, gameid_env, overlay_gameid);

    // some games set env-vars fake value as '1' in case of 2780710
    if (appid_env != 0 && appid_env != 1) {
        appid = appid_env;
    }

    if (gameid_env != 0 && gameid_env != 1) {
        appid = gameid_env;
    }

    if (overlay_gameid != 0 && overlay_gameid != 1) {
        appid = overlay_gameid;
    }

    // try steam_settings folder
    char array[10] = {};
    array[0] = '0';
    if (!appid) {
        Local_Storage::get_file_data(Local_Storage::get_game_settings_path() + "steam_appid.txt", array, sizeof(array) - 1);
        try {
            appid = std::stoul(array);
        } catch (...) {}
    }

    // try current dir
    if (!appid) {
        memset(array, 0, sizeof(array));
        array[0] = '0';
        Local_Storage::get_file_data("steam_appid.txt", array, sizeof(array) - 1);
        try {
            appid = std::stoul(array);
        } catch (...) {}
    }

    // try exe dir
    if (!appid) {
        memset(array, 0, sizeof(array));
        array[0] = '0';
        Local_Storage::get_file_data(program_path + "steam_appid.txt", array, sizeof(array) - 1);
        try {
            appid = std::stoul(array);
        } catch (...) {}
    }

    PRINT_DEBUG("final appid = %u", appid);
    return appid;
}

// user::saves::local_save_path
static bool parse_local_save(std::string &save_path)
{
    std::string env_save_path = get_env_variable("GseSavePath");
    if (env_save_path.length()) {
        if (env_save_path.back() != *PATH_SEPARATOR) {
            env_save_path.push_back(*PATH_SEPARATOR);
        }

        save_path = env_save_path;
        PRINT_DEBUG("using local save path '%s'", save_path.c_str());
        return true;
    }

    auto ptr = ini.GetValue("user::saves", "local_save_path");
    if (!ptr || !ptr[0]) return false;
    
    save_path = common_helpers::to_absolute(common_helpers::string_strip(ptr), Local_Storage::get_program_path());
    if (save_path.size() && save_path.back() != *PATH_SEPARATOR) {
        save_path.push_back(*PATH_SEPARATOR);
    }
    PRINT_DEBUG("using local save path '%s'", save_path.c_str());
    return true;
}

// main::connectivity::listen_port
static uint16 parse_listen_port(class Local_Storage *local_storage)
{
    uint16 port = static_cast<uint16>(ini.GetLongValue("main::connectivity", "listen_port"));
    if (port == 0) {
        port = DEFAULT_PORT;
    }
    return port;
}

// user::general::account_name
static std::string parse_account_name(class Local_Storage *local_storage)
{
    auto name = ini.GetValue("user::general", "account_name");
    if (!name || !name[0]) {
        name = DEFAULT_NAME;
        save_global_ini_value(
            local_storage,
            config_ini_user,
            "user::general", "account_name", IniValue(name),
            "user account name"
        );
    }
    return std::string(name);
}

// user::general::account_steamid
static CSteamID parse_user_steam_id(class Local_Storage *local_storage)
{
    char array_steam_id[32] = {};
    CSteamID user_id((uint64)std::atoll(ini.GetValue("user::general", "account_steamid", "0")));
    if (!user_id.IsValid()) {
        user_id = generate_steam_id_user();
        char temp_text[32]{};
        snprintf(temp_text, sizeof(temp_text), "%llu", (uint64)user_id.ConvertToUint64());
        save_global_ini_value(
            local_storage,
            config_ini_user,
            "user::general", "account_steamid", IniValue(temp_text),
            "Steam64 format"
        );
    }

    return user_id;
}

// user::general::alt_steamid
static CSteamID parse_alt_steam_id(class Local_Storage* local_storage)
{
    CSteamID alt_steam_id((uint64)std::atoll(ini.GetValue("user::general", "alt_steamid", "0")));
    if (!alt_steam_id.IsValid()) {
        return CSteamID();
    }

    PRINT_DEBUG("Alt Steam ID: %llu", alt_steam_id);
    return alt_steam_id;
}

// user::general::alt_steamid_count
static uint32 parse_alt_steamid_count(class Local_Storage* local_storage)
{
    uint32 count = static_cast<uint32>(ini.GetLongValue("user::general", "alt_steamid_count"));
    PRINT_DEBUG("Alt Steam ID count: %u", (uint32)count);
    return (uint32)count;
}

// user::general::ticket
static void parse_encrypted_app_ticket(class Settings *settings_client, class Settings *settings_server)
{
    std::string ticketValue(common_helpers::string_strip(ini.GetValue("user::general", "ticket", "")));
    if (ticketValue.size()) {
        std::vector<uint8_t> ticket = base64_decode(ticketValue);
        settings_client->customEncryptedAppTicket = ticket;
        settings_server->customEncryptedAppTicket = ticket;
    }
}

// user::general::language
// valid list: https://partner.steamgames.com/doc/store/localization/languages
static std::string parse_current_language(class Local_Storage *local_storage)
{
    auto lang = ini.GetValue("user::general", "language");
    if (!lang || !lang[0]) {
        lang = DEFAULT_LANGUAGE;
        save_global_ini_value(
            local_storage,
            config_ini_user,
            "user::general", "language", IniValue(lang),
            "the language reported to the game, default is 'english', check 'API language code' in https://partner.steamgames.com/doc/store/localization/languages"
        );
    }

    return common_helpers::to_lower(std::string(lang));
}

// supported_languages.txt
// valid list: https://partner.steamgames.com/doc/store/localization/languages
static std::set<std::string> parse_supported_languages(class Local_Storage *local_storage, std::string &language)
{
    std::set<std::string> supported_languages{};

    std::string lang_config_path = Local_Storage::get_game_settings_path() + "supported_languages.txt";
    std::ifstream input( std::filesystem::u8path(lang_config_path) );

    std::string first_language{};
    if (input.is_open()) {
        common_helpers::consume_bom(input);
        for( std::string line; getline( input, line ); ) {
            if (!line.empty() && line.back() == '\n') {
                line.pop_back();
            }

            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            try {
                std::string lang = common_helpers::to_lower(line);
                if (!first_language.size()) first_language = lang;
                supported_languages.insert(lang);
                PRINT_DEBUG("Added supported_language %s", lang.c_str());
            } catch (...) {}
        }
    }

    // if the current emu language is not in the supported languages list
    if (!supported_languages.count(language)) {
        if (first_language.size()) { // get the first supported language if the list wasn't empty
            PRINT_DEBUG("[?] Your language '%s' isn't found in supported_languages.txt, using '%s' instead", language.c_str(), first_language.c_str());
            language = first_language;
        } else { // otherwise just lie and add it then!
            supported_languages.insert(language);
            PRINT_DEBUG("Forced current language '%s' into supported_languages", language.c_str());
        }
    }

    return supported_languages;
}

static void parse_purchase_date(class Settings* settings_client, Settings* settings_server)
{
    const char* raw_purchase_date = ini.GetValue("app::general", "purchase_date", "");

    std::chrono::system_clock::time_point purchase_date;

    std::tm time{};
    std::istringstream is{ raw_purchase_date };
    is.imbue(std::locale("")); // Default to system locale
    is >> std::get_time(&time, "%Y/%m/%d %H:%M:%S");

    // if date is formatted incorrectly
    if (is.fail()) {
        // default to 4 days ago
        purchase_date = startup_time - std::chrono::hours(24 * 4);
    } else {
        purchase_date = std::chrono::system_clock::from_time_t(std::mktime(&time));
    }

    settings_client->set_purchase_date(purchase_date);
    settings_server->set_purchase_date(purchase_date);
}

// app::dlcs
static void parse_dlc(class Settings *settings_client, class Settings *settings_server)
{
    constexpr static const char unlock_all_key[] = "unlock_all";

    bool unlock_all = ini.GetBoolValue("app::dlcs", unlock_all_key, true);
    if (unlock_all) {
        PRINT_DEBUG("unlocking all DLCs");
        settings_client->unlockAllDLC(true);
        settings_server->unlockAllDLC(true);
    } else {
        PRINT_DEBUG("locking all DLCs");
        settings_client->unlockAllDLC(false);
        settings_server->unlockAllDLC(false);
    }

    std::list<CSimpleIniA::Entry> dlcs_keys{};
    if (!ini.GetAllKeys("app::dlcs", dlcs_keys) || dlcs_keys.empty()) return;

    // remove the unlock all key so we can iterate through the DLCs
    dlcs_keys.remove_if([](const CSimpleIniA::Entry &item){
        return common_helpers::str_cmp_insensitive(item.pItem, unlock_all_key);
    });

    for (const auto &dlc_key : dlcs_keys) {
        AppId_t appid = (AppId_t)std::stoul(dlc_key.pItem);
        if (!appid) continue;
        
        auto name = ini.GetValue("app::dlcs", dlc_key.pItem, "unknown DLC");
        PRINT_DEBUG("adding DLC: [%u] = '%s'", appid, name);
        settings_client->addDLC(appid, name, true);
        settings_server->addDLC(appid, name, true);
    }
}

// app::paths
static void parse_app_paths(class Settings *settings_client, Settings *settings_server, const std::string &program_path)
{
    std::list<CSimpleIniA::Entry> ids{};
    if (!ini.GetAllKeys("app::paths", ids) || ids.empty()) return;

    for (const auto &id : ids) {
        auto val_ptr = ini.GetValue("app::paths", id.pItem);
        // NOTE: empty path means we actively disable the path to the appid specified
        if (!val_ptr) continue;

        AppId_t appid = (AppId_t)std::stoul(id.pItem);
        std::string rel_path(val_ptr);
        std::string path{};
        if (rel_path.size())
            path = canonical_path(program_path + rel_path);

        if (appid) {
            if (!rel_path.size() || path.size()) {
                PRINT_DEBUG("Adding app path: %u|%s|%s", appid, rel_path.c_str(), path.c_str());
                settings_client->setAppInstallPath(appid, path);
                settings_server->setAppInstallPath(appid, path);
            } else {
                PRINT_DEBUG("Error adding app path for: %u does this path exist? |%s|", appid, rel_path.c_str());
            }
        }
    }
}

// ---- Binary VDF parser + auto-generator for UserGameStatsSchema_<appid>.bin ----

static bool schema_vdf_read_cstr(const uint8_t *data, size_t len, size_t &pos, std::string &out)
{
    const size_t start = pos;
    while (pos < len && data[pos] != 0) ++pos;
    if (pos >= len) return false;
    out.assign(reinterpret_cast<const char*>(data + start), pos - start);
    ++pos; // consume null terminator
    return true;
}

static bool schema_vdf_parse_node(const uint8_t *data, size_t len, size_t &pos, nlohmann::json &out)
{
    out = nlohmann::json::object();
    while (pos < len) {
        const uint8_t type = data[pos++];
        if (type == 0x08) return true; // TYPE_END
        std::string key;
        if (!schema_vdf_read_cstr(data, len, pos, key)) return false;

        if (type == 0x00) { // TYPE_SUBKEY
            nlohmann::json child;
            if (!schema_vdf_parse_node(data, len, pos, child)) return false;
            out[key] = std::move(child);
        } else if (type == 0x01) { // TYPE_STRING
            std::string val;
            if (!schema_vdf_read_cstr(data, len, pos, val)) return false;
            out[key] = val;
        } else if (type == 0x02) { // TYPE_INT32
            if (pos + 4 > len) return false;
            int32_t v; memcpy(&v, data + pos, 4); pos += 4;
            out[key] = v;
        } else if (type == 0x03) { // TYPE_FLOAT32
            if (pos + 4 > len) return false;
            float v; memcpy(&v, data + pos, 4); pos += 4;
            out[key] = v;
        } else if (type == 0x07) { // TYPE_UINT64
            if (pos + 8 > len) return false;
            uint64_t v; memcpy(&v, data + pos, 8); pos += 8;
            out[key] = v;
        } else {
            return false; // unknown type
        }
    }
    return true; // EOF is valid at root level
}

// FNV-1a 64-bit content hash (for detecting .bin file replacements)
static uint64_t schema_fnv1a_64(const uint8_t *data, size_t len)
{
    uint64_t hash = 14695981039346656037ULL;
    for (size_t i = 0; i < len; ++i) {
        hash ^= static_cast<uint64_t>(data[i]);
        hash *= 1099511628211ULL;
    }
    return hash;
}

// Steam schemas can describe a stat's type either as a string ("ACHIEVEMENTS",
// "INT", ...) or numerically ("type_int": 1..5). Resolve both forms to a
// lowercase canonical string so achievement groups are not mistaken for unknown stats.
static std::string schema_stat_type_name(const nlohmann::json &node)
{
    auto type_from_int = [](int64_t type_int) -> const char * {
        switch (type_int) {
        case 1: return "int";
        case 2: return "float";
        case 3: return "avgrate";
        case 4: return "achievements";
        case 5: return "groupachievements";
        default: return "";
        }
    };
    auto normalize = [](std::string value) -> std::string {
        std::transform(value.begin(), value.end(), value.begin(),
                       [](unsigned char c){ return (unsigned char)std::tolower(c); });
        return value;
    };
    auto is_known = [](const std::string &value) -> bool {
        return value == "int" || value == "float" || value == "avgrate"
            || value == "achievements" || value == "groupachievements";
    };

    for (const char *key : {"type", "type_int"}) {
        if (!node.contains(key)) continue;
        const auto &value = node[key];
        if (value.is_string()) {
            std::string resolved = normalize(value.get<std::string>());
            if (is_known(resolved)) return resolved;
        } else if (value.is_number_integer()) {
            const char *resolved = type_from_int(value.get<int64_t>());
            if (resolved[0]) return resolved;
        } else if (value.is_number_unsigned()) {
            const char *resolved = type_from_int(static_cast<int64_t>(value.get<uint64_t>()));
            if (resolved[0]) return resolved;
        }
    }
    if (node.contains("type") && node["type"].is_string()) {
        return normalize(node["type"].get<std::string>());
    }
    return {};
}

// Try to auto-generate steam_settings/achievements.json, steam_settings/stats.json
// and steam_settings/achievements.sets.json from a UserGameStatsSchema_<appid>.bin
// placed in the steam_settings folder.
// - If any JSON is missing:           generate the missing one.
// - If the .bin changed (hash diff):  force-regenerate all and update the stored hash.
// Hash is stored in UserGameStatsSchema_<appid>.bin.hash alongside the bin.
static void try_gen_settings_from_schema_bin(class Settings *settings_client, class Settings *settings_server)
{
    const std::string settings_path = Local_Storage::get_game_settings_path();
    const uint32 appid = settings_client->get_local_game_id().AppID();
    const std::string appid_str = std::to_string(appid);

    const std::string schema_path = settings_path + "UserGameStatsSchema_" + appid_str + ".bin";
    if (!std::filesystem::exists(std::filesystem::u8path(schema_path))) return;

    // Read the binary schema file first (raw bytes needed for hash computation)
    std::ifstream ifs(std::filesystem::u8path(schema_path), std::ios::binary | std::ios::ate);
    if (!ifs) {
        PRINT_DEBUG("schema_gen: failed to open schema file");
        return;
    }
    const auto fsz = ifs.tellg();
    ifs.seekg(0);
    if (fsz <= 0 || static_cast<size_t>(fsz) > 16 * 1024 * 1024) {
        PRINT_DEBUG("schema_gen: schema file size invalid");
        return;
    }
    std::vector<uint8_t> raw(static_cast<size_t>(fsz));
    ifs.read(reinterpret_cast<char*>(raw.data()), fsz);
    ifs.close();

    // Compare current hash against stored value to detect bin replacements
    const uint64_t cur_hash = schema_fnv1a_64(raw.data(), raw.size());
    const std::string hash_path = settings_path + "UserGameStatsSchema_" + appid_str + ".bin.hash";

    uint64_t stored_hash = ~cur_hash; // intentionally different until proven equal
    {
        std::ifstream hf(std::filesystem::u8path(hash_path));
        if (hf) {
            std::string hex;
            hf >> hex;
            try { stored_hash = std::stoull(hex, nullptr, 16); } catch (...) {}
        }
    }

    const bool bin_changed      = (cur_hash != stored_hash);
    const bool ach_json_exists   = std::filesystem::exists(std::filesystem::u8path(settings_path + "achievements.json"));
    const bool stats_json_exists = std::filesystem::exists(std::filesystem::u8path(settings_path + "stats.json"));
    const bool ach_groups_exists = std::filesystem::exists(std::filesystem::u8path(settings_path + Settings::achievements_sets_file));
    // Decide whether to write JSON files (skip if the user opted out)
    const bool need_ach        = !settings_client->no_write_schema_achievements_json && (bin_changed || !ach_json_exists);
    const bool need_stats      = !settings_client->no_write_schema_stats_json         && (bin_changed || !stats_json_exists);
    const bool need_ach_groups = !settings_client->no_write_schema_achievements_json && (bin_changed || !ach_groups_exists);
    // Always parse if any no-write flag is set (need cache for fallback) or if files must be written
    const bool need_parse = need_ach || need_stats || need_ach_groups
                         || settings_client->no_write_schema_achievements_json
                         || settings_client->no_write_schema_stats_json;
    if (!need_parse) return;

    PRINT_DEBUG("schema_gen: %s — generating config files", bin_changed ? "bin changed" : "first run");

    // Parse binary VDF
    nlohmann::json vdf;
    size_t pos = 0;
    if (!schema_vdf_parse_node(raw.data(), raw.size(), pos, vdf)) {
        PRINT_DEBUG("schema_gen: failed to parse VDF in '%s'", schema_path.c_str());
        return;
    }

    // Navigate: root[appid_str]["stats"]
    if (!vdf.contains(appid_str) || !vdf[appid_str].is_object()) {
        PRINT_DEBUG("schema_gen: appid '%s' not found in VDF", appid_str.c_str());
        return;
    }
    const auto &app_node = vdf[appid_str];
    if (!app_node.contains("stats") || !app_node["stats"].is_object()) {
        PRINT_DEBUG("schema_gen: no 'stats' node in schema for appid '%s'", appid_str.c_str());
        return;
    }
    const auto &stats_node = app_node["stats"];

    // Convert any JSON numeric/string value to a plain string
    auto json_val_to_str = [](const nlohmann::json &v) -> std::string {
        if (v.is_string())          return v.get<std::string>();
        if (v.is_number_integer())  return std::to_string(v.get<int64_t>());
        if (v.is_number_unsigned()) return std::to_string(v.get<uint64_t>());
        if (v.is_number_float())    return std::to_string(v.get<double>());
        return "0";
    };
    auto json_val_to_int = [](const nlohmann::json &v, int64_t fallback) -> int64_t {
        try {
            if (v.is_number_integer())  return v.get<int64_t>();
            if (v.is_number_unsigned()) return static_cast<int64_t>(v.get<uint64_t>());
            if (v.is_number_float())    return static_cast<int64_t>(v.get<double>());
            if (v.is_string())          return std::stoll(v.get<std::string>());
        } catch (...) {}
        return fallback;
    };

    nlohmann::json achievements_arr      = nlohmann::json::array();
    nlohmann::json stats_arr             = nlohmann::json::array();
    nlohmann::json achievement_groups_arr = nlohmann::json::array();
    static const nlohmann::json empty_obj = nlohmann::json::object();
    std::unordered_map<std::string, size_t> group_index_by_id;

    if (app_node.contains("groups") && app_node["groups"].is_object()) {
        for (const auto &[groupid, gval] : app_node["groups"].items()) {
            if (!gval.is_object()) continue;

            nlohmann::json group_name = gval.contains("name") ? gval["name"] : nlohmann::json(std::string{});
            if (!group_name.is_string() && !group_name.is_object()) group_name = std::string{};

            int64_t fallback_order = static_cast<int64_t>(achievement_groups_arr.size());
            try { fallback_order = std::stoll(groupid); } catch (...) {}
            const int64_t order = json_val_to_int(
                gval.contains("order") ? gval["order"] : nlohmann::json(), fallback_order);

            nlohmann::json group_entry = {
                {"groupid", groupid},
                {"name", group_name},
                {"order", order},
                {"achievementApiNames", nlohmann::json::array()},
            };
            if (gval.contains("dlcappid")) {
                const int64_t dlc_appid = json_val_to_int(gval["dlcappid"], 0);
                if (dlc_appid > 0) group_entry["dlcappid"] = dlc_appid;
            }

            group_index_by_id[groupid] = achievement_groups_arr.size();
            achievement_groups_arr.push_back(std::move(group_entry));
        }
    }

    for (const auto &[gid, gval] : stats_node.items()) {
        if (!gval.is_object()) continue;

        const std::string gtype = schema_stat_type_name(gval);

        if (gtype == "achievements" || gtype == "groupachievements") {
            if (!gval.contains("bits") || !gval["bits"].is_object()) continue;
            const auto &bits = gval["bits"];

            for (const auto &[bit, bval] : bits.items()) {
                if (!bval.is_object()) continue;
                const std::string api_name = bval.value("name", std::string{});
                if (api_name.empty()) continue;

                const auto &disp = (bval.contains("display") && bval["display"].is_object())
                                   ? bval["display"] : empty_obj;

                // displayName / description: preserve the full language map if present, or plain string
                nlohmann::json display_name = disp.contains("name") ? disp["name"] : nlohmann::json(std::string{});
                nlohmann::json description  = disp.contains("desc") ? disp["desc"] : nlohmann::json(std::string{});
                if (!display_name.is_string() && !display_name.is_object()) display_name = std::string{};
                if (!description.is_string()  && !description.is_object())  description  = std::string{};

                int hidden = 0;
                if (disp.contains("hidden")) {
                    const auto &h = disp["hidden"];
                    if (h.is_number())      hidden = h.get<int>();
                    else if (h.is_string()) { try { hidden = std::stoi(h.get<std::string>()); } catch (...) {} }
                }

                std::string icon      = disp.value("icon",      std::string{});
                std::string icon_gray = disp.value("icon_gray", std::string{});
                if (icon_gray.empty()) icon_gray = disp.value("icongray", std::string{});
                // Prefix icon paths with "img/" to match expected format
                if (!icon.empty()      && icon.rfind("img/", 0)      != 0) icon      = "img/" + icon;
                if (!icon_gray.empty() && icon_gray.rfind("img/", 0) != 0) icon_gray = "img/" + icon_gray;

                nlohmann::json ach_entry = {
                    {"name",        api_name},
                    {"displayName", display_name},
                    {"description", description},
                    {"hidden",      hidden},
                    {"icon",        icon},
                    {"icon_gray",   icon_gray},
                    {"_group",      gid},
                    {"_bit",        bit},
                };

                // Progress tracking (optional)
                if (bval.contains("progress") && bval["progress"].is_object()) {
                    const auto &prog = bval["progress"];
                    const auto &val_node = (prog.contains("value") && prog["value"].is_object())
                                           ? prog["value"] : empty_obj;
                    const std::string op1 = val_node.value("operand1", std::string{});
                    if (!op1.empty()) {
                        const std::string op = val_node.value("operation", std::string("statvalue"));
                        ach_entry["progress"] = {
                            {"value",   {{"operation", op}, {"operand1", op1}}},
                            {"min_val", json_val_to_str(prog.contains("min_val") ? prog["min_val"] : nlohmann::json(0))},
                            {"max_val", json_val_to_str(prog.contains("max_val") ? prog["max_val"] : nlohmann::json(0))},
                        };
                    }
                }

                if (bval.contains("groupid") && (bval["groupid"].is_string() || bval["groupid"].is_number())) {
                    const std::string ach_groupid = json_val_to_str(bval["groupid"]);
                    if (!ach_groupid.empty()) {
                        auto group_it = group_index_by_id.find(ach_groupid);
                        if (group_it != group_index_by_id.end()) {
                            achievement_groups_arr[group_it->second]["achievementApiNames"].push_back(api_name);
                        }
                    }
                }

                achievements_arr.push_back(std::move(ach_entry));
            }
        } else {
            // Regular stat: INT, FLOAT, AVGRATE
            const std::string stat_name = gval.value("name", std::string{});
            if (stat_name.empty()) continue;

            const std::string &stat_type = gtype;
            if (stat_type != "int" && stat_type != "float" && stat_type != "avgrate") continue;

            const std::string default_val_raw = gval.contains("default")
                                            ? json_val_to_str(gval["default"])
                                            : "0";
            // Ensure float/avgrate defaults use decimal notation ("0" -> "0.0", "5" -> "5.0")
            std::string default_val = default_val_raw;
            if ((stat_type == "float" || stat_type == "avgrate") && default_val.find('.') == std::string::npos) {
                default_val += ".0";
            }
            const std::string global_val = default_val; // no real global data available; mirror default
            stats_arr.push_back({{"name", stat_name}, {"type", stat_type}, {"default", default_val}, {"global", global_val}, {"_group", gid}});
        }
    }

    // Sort stats by integer group ID (schema binary gives string-lexicographic order: 1,10,100…)
    std::sort(stats_arr.begin(), stats_arr.end(), [](const nlohmann::json &a, const nlohmann::json &b) {
        try { return std::stoi(a.value("_group", "0")) < std::stoi(b.value("_group", "0")); }
        catch (...) { return false; }
    });

    // Sort achievements by integer group ID then bit position
    std::sort(achievements_arr.begin(), achievements_arr.end(), [](const nlohmann::json &a, const nlohmann::json &b) {
        int ga = 0, gb = 0, ba = 0, bb = 0;
        try { ga = std::stoi(a.value("_group", "0")); } catch (...) {}
        try { gb = std::stoi(b.value("_group", "0")); } catch (...) {}
        try { ba = std::stoi(a.value("_bit",   "0")); } catch (...) {}
        try { bb = std::stoi(b.value("_bit",   "0")); } catch (...) {}
        return ga != gb ? ga < gb : ba < bb;
    });

    // Sort native achievement groups by explicit order, then numeric group id
    std::sort(achievement_groups_arr.begin(), achievement_groups_arr.end(),
              [](const nlohmann::json &a, const nlohmann::json &b) {
        const int64_t oa = a.value("order", int64_t(0));
        const int64_t ob = b.value("order", int64_t(0));
        if (oa != ob) return oa < ob;
        const std::string ga = a.value("groupid", std::string{});
        const std::string gb = b.value("groupid", std::string{});
        try { return std::stoll(ga) < std::stoll(gb); } catch (...) { return ga < gb; }
    });

    // Always populate the in-memory cache so load_achievements_db() and parse_stats()
    // can use it as a fallback when the JSON files are absent or intentionally not written.
    settings_client->schema_achievements_json_str = achievements_arr.dump();
    settings_server->schema_achievements_json_str = achievements_arr.dump();
    settings_client->schema_stats_json_str = stats_arr.dump();
    settings_server->schema_stats_json_str = stats_arr.dump();
    settings_client->schema_achievement_groups_json_str = achievement_groups_arr.dump();
    settings_server->schema_achievement_groups_json_str = achievement_groups_arr.dump();

    if (need_ach) {
        const std::string out_path = settings_path + "achievements.json";
        std::ofstream ofs(std::filesystem::u8path(out_path));
        if (ofs) {
            ofs << achievements_arr.dump(2) << '\n';
            PRINT_DEBUG("schema_gen: wrote achievements.json (%zu entries)", achievements_arr.size());
        } else {
            PRINT_DEBUG("schema_gen: failed to write achievements.json");
        }
    }

    if (need_stats) {
        const std::string out_path = settings_path + "stats.json";
        std::ofstream ofs(std::filesystem::u8path(out_path));
        if (ofs) {
            ofs << stats_arr.dump(2) << '\n';
            PRINT_DEBUG("schema_gen: wrote stats.json (%zu entries)", stats_arr.size());
        } else {
            PRINT_DEBUG("schema_gen: failed to write stats.json");
        }
    }

    if (need_ach_groups) {
        const std::string out_path = settings_path + Settings::achievements_sets_file;
        std::ofstream ofs(std::filesystem::u8path(out_path));
        if (ofs) {
            ofs << achievement_groups_arr.dump(2) << '\n';
            PRINT_DEBUG("schema_gen: wrote achievements.sets.json (%zu entries)", achievement_groups_arr.size());
        } else {
            PRINT_DEBUG("schema_gen: failed to write achievements.sets.json");
        }
    }

    // Persist the hash so the next launch can detect if the bin is replaced
    {
        std::ostringstream oss;
        oss << std::hex << std::setfill('0') << std::setw(16) << cur_hash;
        std::ofstream hf(std::filesystem::u8path(hash_path));
        if (hf) hf << oss.str() << '\n';
    }
}

// leaderboards.txt
static void parse_leaderboards(class Settings *settings_client, class Settings *settings_server)
{
    std::string dlc_config_path = Local_Storage::get_game_settings_path() + "leaderboards.txt";
    std::ifstream input( std::filesystem::u8path(dlc_config_path) );
    if (input.is_open()) {
        common_helpers::consume_bom(input);

        for( std::string line; getline( input, line ); ) {
            if (!line.empty() && line[line.length()-1] == '\n') {
                line.pop_back();
            }

            if (!line.empty() && line[line.length()-1] == '\r') {
                line.pop_back();
            }

            std::string leaderboard{};
            unsigned int sort_method = 0;
            unsigned int display_type = 0;

            std::size_t deliminator = line.find("=");
            if (deliminator != 0 && deliminator != std::string::npos && deliminator != line.size()) {
                leaderboard = line.substr(0, deliminator);
                std::size_t deliminator2 = line.find("=", deliminator + 1);
                if (deliminator2 != std::string::npos && deliminator2 != line.size()) {
                    sort_method = stol(line.substr(deliminator + 1, deliminator2 - (deliminator + 1)));
                    display_type = stol(line.substr(deliminator2 + 1));
                }
            }

            if (leaderboard.size() && sort_method <= k_ELeaderboardSortMethodDescending && display_type <= k_ELeaderboardDisplayTypeTimeMilliSeconds) {
                PRINT_DEBUG("Adding leaderboard: %s|%u|%u", leaderboard.c_str(), sort_method, display_type);
                settings_client->setLeaderboard(leaderboard, (ELeaderboardSortMethod)sort_method, (ELeaderboardDisplayType)display_type);
                settings_server->setLeaderboard(leaderboard, (ELeaderboardSortMethod)sort_method, (ELeaderboardDisplayType)display_type);
            } else {
                PRINT_DEBUG("Error adding leaderboard for: '%s', are sort method %u or display type %u valid?", leaderboard.c_str(), sort_method, display_type);
            }
        }
    }

}

// stats.json
static void parse_stats(class Settings *settings_client, class Settings *settings_server, class Local_Storage *local_storage)
{
    nlohmann::json stats_items;
    std::string stats_json_path = Local_Storage::get_game_settings_path() + "stats.json";
    if (!local_storage->load_json(stats_json_path, stats_items) || !stats_items.is_array() || stats_items.empty()) {
        // Fallback: schema cache populated by try_gen_settings_from_schema_bin() (when no_write_schema_stats_json is set)
        if (!settings_client->schema_stats_json_str.empty()) {
            try { stats_items = nlohmann::json::parse(settings_client->schema_stats_json_str); }
            catch (...) { stats_items = nlohmann::json::array(); }
            PRINT_DEBUG("parse_stats: using schema cache (%zu entries)", stats_items.size());
        }
    }
    if (stats_items.is_array()) {
        for (const auto &stats : stats_items) {
            std::string stat_name;
            std::string stat_type;
            std::string stat_default_value = "0";
            std::string stat_global_value = "0";

            try {
                stat_name = stats.value("name", std::string(""));
                stat_type = stats.value("type", std::string(""));
                stat_default_value = stats.value("default", std::string("0"));
                stat_global_value = stats.value("global", std::string("0"));
            }
            catch (const std::exception &e) {
                (void)e;
                PRINT_DEBUG("Error reading current stat item in stats.json, reason: %s", e.what());
                continue;
            }

            std::transform(stat_type.begin(), stat_type.end(), stat_type.begin(),[](unsigned char c){ return std::tolower(c); });
            struct Stat_config config = {};

            try {
                if (stat_type == "float") {
                    config.type = StatInfo::STAT_TYPE_FLOAT;
                    config.default_value_float = std::stof(stat_default_value);
                    config.global_value_double = std::stod(stat_global_value);
                } else if (stat_type == "int") {
                    config.type = StatInfo::STAT_TYPE_INT;
                    config.default_value_int = std::stol(stat_default_value);
                    config.global_value_int64 = std::stoll(stat_global_value);
                } else if (stat_type == "avgrate") {
                    config.type = StatInfo::STAT_TYPE_AVGRATE;
                    config.default_value_float = std::stof(stat_default_value);
                    config.global_value_double = std::stod(stat_global_value);
                } else {
                    PRINT_DEBUG("Error adding stat %s, type %s isn't valid", stat_name.c_str(), stat_type.c_str());
                    continue;
                }
            } catch (...) {
                PRINT_DEBUG("Error adding stat %s, default value %s or global value %s isn't valid", stat_name.c_str(), stat_default_value.c_str(), stat_global_value.c_str());
                continue;
            }

            if (stat_name.size()) {
                PRINT_DEBUG("Adding stat type: %s|%u|%f|%i", stat_name.c_str(), config.type, config.default_value_float, config.default_value_int);
                settings_client->setStatDefiniton(stat_name, config);
                settings_server->setStatDefiniton(stat_name, config);
            } else {
                PRINT_DEBUG("Error adding stat for: %s, empty name", stat_name.c_str());
            }
        }
    }

}

// depots.txt
static void parse_depots(class Settings *settings_client, class Settings *settings_server)
{
    std::string depots_config_path = Local_Storage::get_game_settings_path() + "depots.txt";
    std::ifstream input( std::filesystem::u8path(depots_config_path) );
    if (input.is_open()) {
        common_helpers::consume_bom(input);
        for( std::string line; getline( input, line ); ) {
            if (!line.empty() && line[line.length()-1] == '\n') {
                line.pop_back();
            }

            if (!line.empty() && line[line.length()-1] == '\r') {
                line.pop_back();
            }

            try {
                DepotId_t depot_id = std::stoul(line);
                settings_client->depots.push_back(depot_id);
                settings_server->depots.push_back(depot_id);
                PRINT_DEBUG("Added depot %u", depot_id);
            } catch (...) {}
        }
    }

}

// subscribed_groups.txt
static void parse_subscribed_groups(class Settings *settings_client, class Settings *settings_server)
{
    std::string depots_config_path = Local_Storage::get_game_settings_path() + "subscribed_groups.txt";
    std::ifstream input( std::filesystem::u8path(depots_config_path) );
    if (input.is_open()) {
        common_helpers::consume_bom(input);
        for( std::string line; getline( input, line ); ) {
            if (!line.empty() && line[line.length()-1] == '\n') {
                line.pop_back();
            }

            if (!line.empty() && line[line.length()-1] == '\r') {
                line.pop_back();
            }

            try {
                uint64 source_id = std::stoull(line);
                settings_client->subscribed_groups.insert(source_id);
                settings_server->subscribed_groups.insert(source_id);
                PRINT_DEBUG("Added source %llu", source_id);
            } catch (...) {}
        }
    }

}

// purchased_keys.txt
static void parse_purchased_keys(class Settings *settings_client, class Settings *settings_server)
{
    std::string purchased_keys_path = Local_Storage::get_game_settings_path() + "purchased_keys.txt";
    std::ifstream input( std::filesystem::u8path(purchased_keys_path) );
    if (input.is_open()) {
        PRINT_DEBUG("Reading purchased keys");
        common_helpers::consume_bom(input);
        for( std::string line; getline( input, line ); ) {
            if (!line.empty() && line[line.length()-1] == '\n') {
                line.pop_back();
            }

            if (!line.empty() && line[line.length()-1] == '\r') {
                line.pop_back();
            }

            // skip empty lines and comments
            if (line.empty() || line[0] == '#') continue;

            try {
                size_t delimiter = line.find('=');
                if (delimiter != std::string::npos) {
                    AppId_t app_id = std::stoul(line.substr(0, delimiter));
                    std::string key = line.substr(delimiter + 1);
                    settings_client->setPurchasedKey(app_id, key);
                    settings_server->setPurchasedKey(app_id, key);
                    PRINT_DEBUG("Added purchased key for app ID %u", app_id);
                }
            } catch (...) {}
        }
    }

}

// installed_app_ids.txt
static void parse_installed_app_Ids(class Settings *settings_client, class Settings *settings_server)
{
    std::string installed_apps_list_path = Local_Storage::get_game_settings_path() + "installed_app_ids.txt";
    std::ifstream input( std::filesystem::u8path(installed_apps_list_path) );
    if (input.is_open()) {
        settings_client->assumeAnyAppInstalled(false);
        settings_server->assumeAnyAppInstalled(false);
        PRINT_DEBUG("Limiting/Locking installed apps");
        common_helpers::consume_bom(input);
        for( std::string line; getline( input, line ); ) {
            if (!line.empty() && line[line.length()-1] == '\n') {
                line.pop_back();
            }

            if (!line.empty() && line[line.length()-1] == '\r') {
                line.pop_back();
            }

            try {
                AppId_t app_id = std::stoul(line);
                settings_client->addInstalledApp(app_id);
                settings_server->addInstalledApp(app_id);
                PRINT_DEBUG("Added installed app with ID %u", app_id);
            } catch (...) {}
        }
    } else {
        settings_client->assumeAnyAppInstalled(true);
        settings_server->assumeAnyAppInstalled(true);
        PRINT_DEBUG("Assuming any app is installed");
    }

}



// steam_settings/mods
static const auto one_week_ago_epoch = std::chrono::duration_cast<std::chrono::seconds>(
    ( startup_time - std::chrono::hours(24 * 7) ).time_since_epoch()
).count();
static const auto two_week_ago_epoch = std::chrono::duration_cast<std::chrono::seconds>(
    ( startup_time - std::chrono::hours(24 * 7 * 2) ).time_since_epoch()
).count();
static const auto three_week_ago_epoch = std::chrono::duration_cast<std::chrono::seconds>(
    ( startup_time - std::chrono::hours(24 * 7 * 3) ).time_since_epoch()
).count();

static size_t get_file_size_safe(const std::string &filepath, const std::string &basepath, int32 default_val = 0)
{
    try
    {
        const auto file_p = common_helpers::to_absolute(filepath, basepath);
        if (file_p.empty()) return default_val;

        size_t size = 0;
        if (common_helpers::file_size(file_p, size)) {
            return size;
        }
    } catch(...) {}
    return default_val;
}

static std::string get_mod_preview_url(const std::string &previewFileName, const std::string &mod_id)
{
    if (previewFileName.empty()) {
        return std::string();
    } else {
        auto settings_folder = std::string(Local_Storage::get_game_settings_path());
        std::replace(settings_folder.begin(), settings_folder.end(), '\\', '/');
        
        return

#if defined(__WINDOWS__)
            "file:///"
#else // on Linux absolute paths start like this: /my/path, so the 3rd slash is already appended
            "file://"
#endif

            + settings_folder + "mod_images/" + mod_id + "/" + previewFileName;
    }
    
}

static void try_parse_mods_file(class Settings *settings_client, Settings *settings_server, nlohmann::json &mod_items, const std::string &mods_folder)
{
    for (auto mod = mod_items.begin(); mod != mod_items.end(); ++mod) {
        try {
            std::string mod_images_fullpath = Local_Storage::get_game_settings_path() + "mods_img" + PATH_SEPARATOR + std::string(mod.key());
            Mod_entry newMod;
            newMod.id = std::stoull(mod.key());
            newMod.title = mod.value().value("title", std::string(mod.key()));

            // make sure this is never empty
            newMod.path = mod.value().value("path", std::string(""));
            if (newMod.path.empty()) {
                newMod.path = mods_folder + PATH_SEPARATOR + std::string(mod.key());
            } else {
                // make sure the path is normalized for current OS, and absolute
                newMod.path = common_helpers::to_absolute(
                    newMod.path,
                    get_full_program_path()
                );
            }

            newMod.fileType = k_EWorkshopFileTypeCommunity;
            newMod.description = mod.value().value("description", std::string(""));
            newMod.steamIDOwner = mod.value().value("steam_id_owner", settings_client->get_local_steam_id().ConvertToUint64());
            newMod.timeCreated = mod.value().value("time_created", (uint32)three_week_ago_epoch);
            newMod.timeUpdated = mod.value().value("time_updated", (uint32)two_week_ago_epoch);
            newMod.timeAddedToUserList = mod.value().value("time_added", (uint32)one_week_ago_epoch);
            newMod.visibility = k_ERemoteStoragePublishedFileVisibilityPublic;
            newMod.banned = false;
            newMod.acceptedForUse = true;
            newMod.tagsTruncated = false;
            newMod.tags = mod.value().value("tags", std::string(""));

            newMod.primaryFileName = mod.value().value("primary_filename", std::string(""));
            int32 primary_filesize = 0;
            if (!newMod.primaryFileName.empty()) {
                primary_filesize = (int32)get_file_size_safe(newMod.primaryFileName, newMod.path, primary_filesize);
            }
            newMod.primaryFileSize = mod.value().value("primary_filesize", primary_filesize);
            
            newMod.previewFileName = mod.value().value("preview_filename", std::string(""));
            int32 preview_filesize = 0;
            if (!newMod.previewFileName.empty()) {
                preview_filesize = (int32)get_file_size_safe(newMod.previewFileName, mod_images_fullpath, preview_filesize);
            }
            newMod.previewFileSize = mod.value().value("preview_filesize", preview_filesize);

            newMod.total_files_sizes = mod.value().value("total_files_sizes", newMod.primaryFileSize);
            newMod.min_game_branch = mod.value().value("min_game_branch", "");
            newMod.max_game_branch = mod.value().value("max_game_branch", "");
            newMod.metadata = mod.value().value("metadata", "");
            
            newMod.workshopItemURL = mod.value().value("workshop_item_url", "https://steamcommunity.com/sharedfiles/filedetails/?id=" + std::string(mod.key()));
            newMod.votesUp = mod.value().value("upvotes", (uint32)500);
            newMod.votesDown = mod.value().value("downvotes", (uint32)12);

            float score = 0.97f;
            try
            {
                score = newMod.votesUp / (float)(newMod.votesUp + newMod.votesDown);
            } catch(...) {}
            newMod.score = mod.value().value("score", score);
            
            newMod.numChildren = mod.value().value("num_children", (uint32)0);
            newMod.previewURL = mod.value().value("preview_url", get_mod_preview_url(newMod.previewFileName, std::string(mod.key())));
            
            settings_client->addMod(newMod.id, newMod.title, newMod.path);
            settings_server->addMod(newMod.id, newMod.title, newMod.path);
            settings_client->addModDetails(newMod.id, newMod);
            settings_server->addModDetails(newMod.id, newMod);
            
            PRINT_DEBUG("  parsed mod '%s':", std::string(mod.key()).c_str());
            PRINT_DEBUG("    path (will be used for primary file): '%s'", newMod.path.c_str());
            PRINT_DEBUG("    images path (will be used for preview file): '%s'", mod_images_fullpath.c_str());
            PRINT_DEBUG("    primary_filename: '%s'", newMod.primaryFileName.c_str());
            PRINT_DEBUG("    primary_filesize: %i bytes", newMod.primaryFileSize);
            PRINT_DEBUG("    primary file handle: %llu", settings_client->getMod(newMod.id).handleFile);
            PRINT_DEBUG("    preview_filename: '%s'", newMod.previewFileName.c_str());
            PRINT_DEBUG("    preview_filesize: %i bytes", newMod.previewFileSize);
            PRINT_DEBUG("    preview file handle: %llu", settings_client->getMod(newMod.id).handlePreviewFile);
            PRINT_DEBUG("    total_files_sizes: %llu", settings_client->getMod(newMod.id).total_files_sizes);
            PRINT_DEBUG("    min_game_branch: '%s'", settings_client->getMod(newMod.id).min_game_branch.c_str());
            PRINT_DEBUG("    max_game_branch: '%s'", settings_client->getMod(newMod.id).max_game_branch.c_str());
            PRINT_DEBUG("    metadata: '%s'", settings_client->getMod(newMod.id).metadata.c_str());
            PRINT_DEBUG("    workshop_item_url: '%s'", newMod.workshopItemURL.c_str());
            PRINT_DEBUG("    preview_url: '%s'", newMod.previewURL.c_str());
        } catch (std::exception& e) {
            const char *errorMessage = e.what();
            PRINT_DEBUG("MODLOADER ERROR: %s", errorMessage);
        }
    }
}

// called if mods.json doesn't exist or invalid
static void try_detect_mods_folder(class Settings *settings_client, Settings *settings_server, const std::string &mods_folder)
{
    std::vector<std::string> all_mods = Local_Storage::get_folders_path(mods_folder);
    for (auto & mod_folder: all_mods) {
        std::string mod_images_fullpath = Local_Storage::get_game_settings_path() + "mods_img" + PATH_SEPARATOR + mod_folder;
        try {
            Mod_entry newMod;
            newMod.id = std::stoull(mod_folder);
            newMod.title = mod_folder;

            // make sure this is never empty
            newMod.path = mods_folder + PATH_SEPARATOR + mod_folder;

            newMod.fileType = k_EWorkshopFileTypeCommunity;
            newMod.description = "mod #" + mod_folder;
            newMod.steamIDOwner = settings_client->get_local_steam_id().ConvertToUint64();
            newMod.timeCreated = (uint32)three_week_ago_epoch;
            newMod.timeUpdated = (uint32)two_week_ago_epoch;
            newMod.timeAddedToUserList = (uint32)one_week_ago_epoch;
            newMod.visibility = k_ERemoteStoragePublishedFileVisibilityPublic;
            newMod.banned = false;
            newMod.acceptedForUse = true;
            newMod.tagsTruncated = false;
            newMod.tags = "";

            std::vector<std::string> mod_primary_files = Local_Storage::get_filenames_path(newMod.path);
            newMod.primaryFileName = mod_primary_files.size() ? mod_primary_files[0] : "";
            newMod.primaryFileSize = (int32)get_file_size_safe(newMod.primaryFileName, newMod.path);

            std::vector<std::string> mod_preview_files = Local_Storage::get_filenames_path(mod_images_fullpath);
            newMod.previewFileName = mod_preview_files.size() ? mod_preview_files[0] : "";
            newMod.previewFileSize = (int32)get_file_size_safe(newMod.previewFileName, mod_images_fullpath);

            newMod.total_files_sizes = newMod.primaryFileSize;

            newMod.workshopItemURL =  "https://steamcommunity.com/sharedfiles/filedetails/?id=" + mod_folder;
            newMod.votesUp = (uint32)500;
            newMod.votesDown = (uint32)12;
            newMod.score = 0.97f;
            newMod.numChildren = (uint32)0;
            newMod.previewURL = get_mod_preview_url(newMod.previewFileName, mod_folder);
            
            settings_client->addMod(newMod.id, newMod.title, newMod.path);
            settings_server->addMod(newMod.id, newMod.title, newMod.path);
            settings_client->addModDetails(newMod.id, newMod);
            settings_server->addModDetails(newMod.id, newMod);
            PRINT_DEBUG("  detected mod '%s':", mod_folder.c_str());
            PRINT_DEBUG("    path (will be used for primary file): '%s'", newMod.path.c_str());
            PRINT_DEBUG("    images path (will be used for preview file): '%s'", mod_images_fullpath.c_str());
            PRINT_DEBUG("    primary_filename: '%s'", newMod.primaryFileName.c_str());
            PRINT_DEBUG("    primary_filesize: %i bytes", newMod.primaryFileSize);
            PRINT_DEBUG("    primary file handle: %llu", settings_client->getMod(newMod.id).handleFile);
            PRINT_DEBUG("    preview_filename: '%s'", newMod.previewFileName.c_str());
            PRINT_DEBUG("    preview_filesize: %i bytes", newMod.previewFileSize);
            PRINT_DEBUG("    preview file handle: %llu", settings_client->getMod(newMod.id).handlePreviewFile);
            PRINT_DEBUG("    total_files_sizes: '%llu'", newMod.total_files_sizes);
            PRINT_DEBUG("    min_game_branch: '%s'", newMod.min_game_branch.c_str());
            PRINT_DEBUG("    max_game_branch: '%s'", newMod.max_game_branch.c_str());
            PRINT_DEBUG("    metadata: '%s'", newMod.metadata.c_str());
            PRINT_DEBUG("    workshop_item_url: '%s'", newMod.workshopItemURL.c_str());
            PRINT_DEBUG("    preview_url: '%s'", newMod.previewURL.c_str());
        } catch (...) {}
    }
}

static void parse_mods_folder(class Settings *settings_client, Settings *settings_server, class Local_Storage *local_storage)
{
    std::string mods_folder = Local_Storage::get_game_settings_path() + "mods";
    nlohmann::json mod_items = nlohmann::json::object();
    static constexpr auto mods_json_file = "mods.json";
    std::string mods_json_path = Local_Storage::get_game_settings_path() + mods_json_file;
    if (local_storage->load_json(mods_json_path, mod_items)) {
        PRINT_DEBUG("Attempting to parse mods.json");
        try_parse_mods_file(settings_client, settings_server, mod_items, mods_folder);
    } else { // invalid mods.json or doesn't exist
        PRINT_DEBUG("Failed to load mods.json, attempting to auto detect mods folder");
        try_detect_mods_folder(settings_client, settings_server, mods_folder);
    }

}



// main::general::crash_printer_location
static void parse_crash_printer_location()
{
    std::string line(common_helpers::string_strip(ini.GetValue("main::general", "crash_printer_location", "")));
    if (line.size()) {
        auto crash_path = common_helpers::to_absolute(line, get_full_program_path());
        if (crash_path.size()) {
            if (crash_printer::init(crash_path)) {
                PRINT_DEBUG("Unhandled crashes will be saved to '%s'", crash_path.c_str());
            } else {
                PRINT_DEBUG("Failed to setup unhandled crash printer with path: '%s'", crash_path.c_str());
            }
        }
    }
}

// auto_accept_invite.txt
static void parse_auto_accept_invite(class Settings *settings_client, class Settings *settings_server)
{
    std::string auto_accept_list_path = Local_Storage::get_game_settings_path() + "auto_accept_invite.txt";
    std::ifstream input( std::filesystem::u8path(auto_accept_list_path) );
    if (input.is_open()) {
        bool accept_any_invite = true;
        common_helpers::consume_bom(input);
        for( std::string line; getline( input, line ); ) {
            line = common_helpers::string_strip(line);
            if (!line.empty()) {
                accept_any_invite = false;
                try {
                    auto friend_id = std::stoull(line);
                    settings_client->addFriendToOverlayAutoAccept((uint64_t)friend_id);
                    settings_server->addFriendToOverlayAutoAccept((uint64_t)friend_id);
                    PRINT_DEBUG("Auto accepting overlay invitations from user with ID (SteamID64) = %llu", friend_id);
                } catch (...) {}
            }
        }

        if (accept_any_invite) {
            PRINT_DEBUG("Auto accepting any overlay invitation");
            settings_client->acceptAnyOverlayInvites(true);
            settings_server->acceptAnyOverlayInvites(true);
        } else {
            settings_client->acceptAnyOverlayInvites(false);
            settings_server->acceptAnyOverlayInvites(false);
        }
    }
}

// auto_send_invite.txt
static void parse_auto_send_invite(class Settings *settings_client, class Settings *settings_server)
{
    std::string auto_send_list_path = Local_Storage::get_game_settings_path() + "auto_send_invite.txt";
    std::ifstream input( std::filesystem::u8path(auto_send_list_path) );
    if (input.is_open()) {
        bool send_any_invite = true;
        common_helpers::consume_bom(input);
        for( std::string line; getline( input, line ); ) {
            line = common_helpers::string_strip(line);
            if (!line.empty()) {
                send_any_invite = false;
                try {
                    auto friend_id = std::stoull(line);
                    settings_client->addFriendToOverlayAutoSend((uint64_t)friend_id);
                    settings_server->addFriendToOverlayAutoSend((uint64_t)friend_id);
                    PRINT_DEBUG("Adding user with ID (SteamID64) = %llu to auto invite list", friend_id);
                } catch (...) {}
            }
        }

        if (send_any_invite) {
            PRINT_DEBUG("Auto sending any overlay invitation");
            settings_client->autoSendAnyOverlayInvites(true);
            settings_server->autoSendAnyOverlayInvites(true);
        } else {
            settings_client->autoSendAnyOverlayInvites(false);
            settings_server->autoSendAnyOverlayInvites(false);
        }
    }
}

// branches.json
static bool parse_branches_file(
    const std::string &base_path, const bool force_load,
    class Settings *settings_client, class Settings *settings_server, class Local_Storage *local_storage)
{
    static constexpr auto branches_json_file = "branches.json";

    std::vector<Branch_Info> result{};
    long public_branch_idx = -1;
    long user_branch_idx = -1;

    std::string branches_file = base_path + branches_json_file;
    auto branches = nlohmann::json{};
    if (!local_storage->load_json(branches_file, branches) && !force_load) {
        return false;
    }

    // app::general::is_beta_branch
    settings_client->is_beta_branch = ini.GetBoolValue("app::general", "is_beta_branch", settings_client->is_beta_branch);
    settings_server->is_beta_branch = ini.GetBoolValue("app::general", "is_beta_branch", settings_server->is_beta_branch);

    // app::general::branch_name
    std::string selected_branch = common_helpers::string_strip(ini.GetValue("app::general", "branch_name", ""));
    if (selected_branch.empty()) {
        selected_branch = "public";
        PRINT_DEBUG("no branch name specified, defaulting to 'public'");
    }
    PRINT_DEBUG("selected branch name '%s'", selected_branch.c_str());

    PRINT_DEBUG("loaded %zu branches from file '%s'", branches.size(), branches_file.c_str());
    auto current_epoch = (uint32)std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    for (const auto &branch_data : branches) {
        auto &new_banch = result.emplace_back(Branch_Info{});
        
        new_banch.name = branch_data.value("name", new_banch.name);
        new_banch.description = branch_data.value("description", new_banch.description);
        new_banch.branch_protected = branch_data.value("protected", new_banch.branch_protected);
        new_banch.build_id = branch_data.value("build_id", new_banch.build_id);
        new_banch.time_updated_epoch = branch_data.value("time_updated", new_banch.time_updated_epoch);
        
        new_banch.flags = EBetaBranchFlags::k_EBetaBranch_Available;
        if (new_banch.branch_protected) {
            new_banch.flags = static_cast<EBetaBranchFlags>(new_banch.flags | EBetaBranchFlags::k_EBetaBranch_Private);
        }
        if (public_branch_idx < 0 && common_helpers::str_cmp_insensitive("public", new_banch.name)) {
            public_branch_idx = static_cast<long>(result.size() - 1);
            PRINT_DEBUG("found default 'public' branch [%li]", public_branch_idx);
        }
        if (user_branch_idx < 0 && common_helpers::str_cmp_insensitive(selected_branch, new_banch.name)) {
            user_branch_idx = static_cast<long>(result.size() - 1);
            PRINT_DEBUG("found your branch '%s' [%li]", selected_branch.c_str(), user_branch_idx);
        }

        PRINT_DEBUG("added branch '%s'", new_banch.name.c_str());
        PRINT_DEBUG("    description '%s'", new_banch.description.c_str());
        PRINT_DEBUG("    branch_protected %i", (int)new_banch.branch_protected);
        PRINT_DEBUG("    build_id %u", new_banch.build_id);
        PRINT_DEBUG("    time_updated_epoch %u", new_banch.time_updated_epoch);
    }

    if (public_branch_idx < 0) {
        PRINT_DEBUG("[?] 'public' branch not found, adding it");
        auto &public_branch = result.emplace_back(Branch_Info{});
        public_branch_idx = static_cast<long>(result.size() - 1);
    }

    if (user_branch_idx < 0) {
        PRINT_DEBUG("[?] selected branch '%s' wasn't loaded, forcing selection to the default 'public'", selected_branch.c_str());
        user_branch_idx = public_branch_idx;
    }

    {
        auto& public_branch = result[public_branch_idx];
        public_branch.name = "public";
        public_branch.flags = static_cast<EBetaBranchFlags>(public_branch.flags | EBetaBranchFlags::k_EBetaBranch_Default | EBetaBranchFlags::k_EBetaBranch_Available);
    }

    {
        auto& user_branch = result[user_branch_idx];
        user_branch.active = true;
        user_branch.flags = static_cast<EBetaBranchFlags>(user_branch.flags | EBetaBranchFlags::k_EBetaBranch_Available | EBetaBranchFlags::k_EBetaBranch_Installed | EBetaBranchFlags::k_EBetaBranch_Selected);
    }

    settings_client->branches = result;
    settings_server->branches = result;

    settings_client->selected_branch_idx = user_branch_idx;
    settings_server->selected_branch_idx = user_branch_idx;

    PRINT_DEBUG("selected branch index in the list [%li]", user_branch_idx);

    return true;
}

// user::general::ip_country
static void parse_ip_country(class Local_Storage *local_storage, class Settings *settings_client, class Settings *settings_server)
{
    std::string line(common_helpers::to_upper(common_helpers::string_strip(ini.GetValue("user::general", "ip_country", ""))));
    if (line.empty()) {
            line = DEFAULT_IP_COUNTRY;
            save_global_ini_value(
                local_storage,
                config_ini_user,
                "user::general", "ip_country", IniValue(line.c_str()),
                "ISO 3166-1-alpha-2 format, use this link to get the 'Alpha-2' country code: https://www.iban.com/country-codes"
            );
    }

    // ISO 3166-1-alpha-2 format is 2 chars only
    if (line.size() == 2) {
        settings_client->ip_country = line;
        settings_server->ip_country = line;
        PRINT_DEBUG("Setting IP country to: '%s'", line.c_str());
    }
}

// overlay::general
static void parse_overlay_general_config(class Settings *settings_client, class Settings *settings_server)
{
    settings_client->disable_overlay = !ini.GetBoolValue("overlay::general", "enable_experimental_overlay", !settings_client->disable_overlay);
    settings_server->disable_overlay = !ini.GetBoolValue("overlay::general", "enable_experimental_overlay", !settings_server->disable_overlay);

    settings_client->enable_overlay_bridge = ini.GetBoolValue("overlay::reshade", "enable_experimental_bridge", settings_client->enable_overlay_bridge);
    settings_server->enable_overlay_bridge = ini.GetBoolValue("overlay::reshade", "enable_experimental_bridge", settings_server->enable_overlay_bridge);

    {
        const char *overlay_lang_raw = ini.GetValue("overlay::general", "language", "");
        if (overlay_lang_raw && overlay_lang_raw[0]) {
            std::string overlay_lang = common_helpers::to_lower(common_helpers::string_strip(overlay_lang_raw));
            if (!overlay_lang.empty()) {
                settings_client->set_overlay_language(overlay_lang.c_str());
                settings_server->set_overlay_language(overlay_lang.c_str());
                PRINT_DEBUG("Setting overlay language to '%s'", overlay_lang.c_str());
            }
        }
    }

    settings_client->disable_overlay_activated_callback = ini.GetBoolValue("overlay::general", "disable_overlay_activated_callback", settings_client->disable_overlay_activated_callback);
    settings_server->disable_overlay_activated_callback = ini.GetBoolValue("overlay::general", "disable_overlay_activated_callback", settings_server->disable_overlay_activated_callback);

    {
        auto val = ini.GetLongValue("overlay::general", "hook_delay_sec", -1);
        if (val >= 0) {
        settings_client->overlay_hook_delay_sec = val;
        settings_server->overlay_hook_delay_sec = val;
        PRINT_DEBUG("Setting overlay hook delay to %i seconds", (int)val);
    }
    }

    {
        auto val = ini.GetLongValue("overlay::general", "renderer_detector_timeout_sec", -1);
        if (val > 0) {
        settings_client->overlay_renderer_detector_timeout_sec = val;
        settings_server->overlay_renderer_detector_timeout_sec = val;
        PRINT_DEBUG("Setting overlay renderer detector timeout to %i seconds", (int)val);
    }
    }

    settings_client->disable_overlay_achievement_notification = ini.GetBoolValue("overlay::general", "disable_achievement_notification", settings_client->disable_overlay_achievement_notification);
    settings_server->disable_overlay_achievement_notification = ini.GetBoolValue("overlay::general", "disable_achievement_notification", settings_server->disable_overlay_achievement_notification);

    settings_client->disable_overlay_friend_notification = ini.GetBoolValue("overlay::general", "disable_friend_notification", settings_client->disable_overlay_friend_notification);
    settings_server->disable_overlay_friend_notification = ini.GetBoolValue("overlay::general", "disable_friend_notification", settings_server->disable_overlay_friend_notification);

    settings_client->disable_overlay_achievement_progress = ini.GetBoolValue("overlay::general", "disable_achievement_progress", settings_client->disable_overlay_achievement_progress);
    settings_server->disable_overlay_achievement_progress = ini.GetBoolValue("overlay::general", "disable_achievement_progress", settings_server->disable_overlay_achievement_progress);

    settings_client->disable_overlay_warning_any = ini.GetBoolValue("overlay::general", "disable_warning_any", settings_client->disable_overlay_warning_any);
    settings_server->disable_overlay_warning_any = ini.GetBoolValue("overlay::general", "disable_warning_any", settings_server->disable_overlay_warning_any);

    settings_client->disable_overlay_warning_bad_appid = ini.GetBoolValue("overlay::general", "disable_warning_bad_appid", settings_client->disable_overlay_warning_bad_appid);
    settings_server->disable_overlay_warning_bad_appid = ini.GetBoolValue("overlay::general", "disable_warning_bad_appid", settings_server->disable_overlay_warning_bad_appid);

    settings_client->disable_overlay_warning_local_save = ini.GetBoolValue("overlay::general", "disable_warning_local_save", settings_client->disable_overlay_warning_local_save);
    settings_server->disable_overlay_warning_local_save = ini.GetBoolValue("overlay::general", "disable_warning_local_save", settings_server->disable_overlay_warning_local_save);

    settings_client->overlay_show_button_user_info = ini.GetBoolValue("overlay::general", "show_button_user_info", settings_client->overlay_show_button_user_info);
    settings_server->overlay_show_button_user_info = ini.GetBoolValue("overlay::general", "show_button_user_info", settings_server->overlay_show_button_user_info);

    settings_client->overlay_show_button_achievements = ini.GetBoolValue("overlay::general", "show_button_achievements", settings_client->overlay_show_button_achievements);
    settings_server->overlay_show_button_achievements = ini.GetBoolValue("overlay::general", "show_button_achievements", settings_server->overlay_show_button_achievements);

    settings_client->overlay_show_button_test_achievement = ini.GetBoolValue("overlay::general", "show_button_test_achievement", settings_client->overlay_show_button_test_achievement);
    settings_server->overlay_show_button_test_achievement = ini.GetBoolValue("overlay::general", "show_button_test_achievement", settings_server->overlay_show_button_test_achievement);

    settings_client->overlay_show_button_copy_id = ini.GetBoolValue("overlay::general", "show_button_copy_id", settings_client->overlay_show_button_copy_id);
    settings_server->overlay_show_button_copy_id = ini.GetBoolValue("overlay::general", "show_button_copy_id", settings_server->overlay_show_button_copy_id);

    settings_client->overlay_show_button_screenshots = ini.GetBoolValue("overlay::general", "show_button_screenshots", settings_client->overlay_show_button_screenshots);
    settings_server->overlay_show_button_screenshots = ini.GetBoolValue("overlay::general", "show_button_screenshots", settings_server->overlay_show_button_screenshots);

    settings_client->overlay_show_button_history = ini.GetBoolValue("overlay::general", "show_button_history", settings_client->overlay_show_button_history);
    settings_server->overlay_show_button_history = ini.GetBoolValue("overlay::general", "show_button_history", settings_server->overlay_show_button_history);

    settings_client->overlay_show_button_settings = ini.GetBoolValue("overlay::general", "show_button_settings", settings_client->overlay_show_button_settings);
    settings_server->overlay_show_button_settings = ini.GetBoolValue("overlay::general", "show_button_settings", settings_server->overlay_show_button_settings);

    settings_client->overlay_show_checkbox_fps = ini.GetBoolValue("overlay::general", "show_checkbox_fps", settings_client->overlay_show_checkbox_fps);
    settings_server->overlay_show_checkbox_fps = ini.GetBoolValue("overlay::general", "show_checkbox_fps", settings_server->overlay_show_checkbox_fps);

    settings_client->overlay_show_checkbox_frametime = ini.GetBoolValue("overlay::general", "show_checkbox_frametime", settings_client->overlay_show_checkbox_frametime);
    settings_server->overlay_show_checkbox_frametime = ini.GetBoolValue("overlay::general", "show_checkbox_frametime", settings_server->overlay_show_checkbox_frametime);

    settings_client->overlay_show_checkbox_playtime = ini.GetBoolValue("overlay::general", "show_checkbox_playtime", settings_client->overlay_show_checkbox_playtime);
    settings_server->overlay_show_checkbox_playtime = ini.GetBoolValue("overlay::general", "show_checkbox_playtime", settings_server->overlay_show_checkbox_playtime);
    
    settings_client->overlay_upload_achs_icons_to_gpu = ini.GetBoolValue("overlay::general", "upload_achievements_icons_to_gpu", settings_client->overlay_upload_achs_icons_to_gpu);
    settings_server->overlay_upload_achs_icons_to_gpu = ini.GetBoolValue("overlay::general", "upload_achievements_icons_to_gpu", settings_server->overlay_upload_achs_icons_to_gpu);

    settings_client->overlay_achievement_sort_by_global_percent = ini.GetBoolValue("overlay::general", "sort_achievements_by_global_percent", settings_client->overlay_achievement_sort_by_global_percent);
    settings_server->overlay_achievement_sort_by_global_percent = ini.GetBoolValue("overlay::general", "sort_achievements_by_global_percent", settings_server->overlay_achievement_sort_by_global_percent);

    settings_client->overlay_always_show_user_info = ini.GetBoolValue("overlay::general", "overlay_always_show_user_info", settings_client->overlay_always_show_user_info);
    settings_server->overlay_always_show_user_info = ini.GetBoolValue("overlay::general", "overlay_always_show_user_info", settings_server->overlay_always_show_user_info);

    settings_client->overlay_always_show_fps = ini.GetBoolValue("overlay::general", "overlay_always_show_fps", settings_client->overlay_always_show_fps);
    settings_server->overlay_always_show_fps = ini.GetBoolValue("overlay::general", "overlay_always_show_fps", settings_server->overlay_always_show_fps);
    
    settings_client->overlay_always_show_frametime = ini.GetBoolValue("overlay::general", "overlay_always_show_frametime", settings_client->overlay_always_show_frametime);
    settings_server->overlay_always_show_frametime = ini.GetBoolValue("overlay::general", "overlay_always_show_frametime", settings_server->overlay_always_show_frametime);

    settings_client->overlay_always_show_playtime = ini.GetBoolValue("overlay::general", "overlay_always_show_playtime", settings_client->overlay_always_show_playtime);
    settings_server->overlay_always_show_playtime = ini.GetBoolValue("overlay::general", "overlay_always_show_playtime", settings_server->overlay_always_show_playtime);

    // detailed stats display options
    settings_client->overlay_show_fps_graph = ini.GetBoolValue("overlay::general", "overlay_show_fps_graph", settings_client->overlay_show_fps_graph);
    settings_server->overlay_show_fps_graph = ini.GetBoolValue("overlay::general", "overlay_show_fps_graph", settings_server->overlay_show_fps_graph);
    settings_client->overlay_show_frametime_graph = ini.GetBoolValue("overlay::general", "overlay_show_frametime_graph", settings_client->overlay_show_frametime_graph);
    settings_server->overlay_show_frametime_graph = ini.GetBoolValue("overlay::general", "overlay_show_frametime_graph", settings_server->overlay_show_frametime_graph);
    settings_client->overlay_show_min_max_avg = ini.GetBoolValue("overlay::general", "overlay_show_min_max_avg", settings_client->overlay_show_min_max_avg);
    settings_server->overlay_show_min_max_avg = ini.GetBoolValue("overlay::general", "overlay_show_min_max_avg", settings_server->overlay_show_min_max_avg);
    settings_client->overlay_show_percentile_1 = ini.GetBoolValue("overlay::general", "overlay_show_percentile_1", settings_client->overlay_show_percentile_1);
    settings_server->overlay_show_percentile_1 = ini.GetBoolValue("overlay::general", "overlay_show_percentile_1", settings_server->overlay_show_percentile_1);
    settings_client->overlay_show_percentile_5 = ini.GetBoolValue("overlay::general", "overlay_show_percentile_5", settings_client->overlay_show_percentile_5);
    settings_server->overlay_show_percentile_5 = ini.GetBoolValue("overlay::general", "overlay_show_percentile_5", settings_server->overlay_show_percentile_5);
    settings_client->overlay_show_percentile_01 = ini.GetBoolValue("overlay::general", "overlay_show_percentile_01", settings_client->overlay_show_percentile_01);
    settings_server->overlay_show_percentile_01 = ini.GetBoolValue("overlay::general", "overlay_show_percentile_01", settings_server->overlay_show_percentile_01);
    {
        auto val = ini.GetLongValue("overlay::general", "overlay_graph_timeframe_sec", settings_client->overlay_graph_timeframe_sec);
        if (val >= 1 && val <= 30) {
            settings_client->overlay_graph_timeframe_sec = (int)val;
            settings_server->overlay_graph_timeframe_sec = (int)val;
        }
    }
    settings_client->enable_screenshot = ini.GetBoolValue("overlay::general", "enable_screenshot", settings_client->enable_screenshot);
    settings_server->enable_screenshot = ini.GetBoolValue("overlay::general", "enable_screenshot", settings_server->enable_screenshot);

    {
        auto val = ini.GetLongValue("overlay::general", "fps_averaging_window", settings_client->overlay_fps_avg_window);
        if (val > 0) {
            settings_client->overlay_fps_avg_window = val;        
        }
    }

    {
        auto val = ini.GetLongValue("overlay::general", "fps_averaging_window", settings_server->overlay_fps_avg_window);
        if (val > 0) {
            settings_server->overlay_fps_avg_window = val;        
        }
    }

}

// main::misc::steam_game_stats_reports_dir
static void parse_steam_game_stats_reports_dir(class Settings *settings_client, class Settings *settings_server)
{
    std::string line(common_helpers::string_strip(ini.GetValue("main::misc", "steam_game_stats_reports_dir", "")));
    if (line.size()) {
        auto folder = common_helpers::to_absolute(line, get_full_program_path());
        if (folder.size()) {
            PRINT_DEBUG("ISteamGameStats reports will be saved to '%s'", folder.c_str());
            settings_client->steam_game_stats_reports_dir = folder;
            settings_server->steam_game_stats_reports_dir = folder;
        }
    }
}

// mainly enable/disable features
static void parse_simple_features(class Settings *settings_client, class Settings *settings_server)
{
    // [main::general]
    settings_client->enable_new_app_ticket = ini.GetBoolValue("main::general", "new_app_ticket", settings_client->enable_new_app_ticket);
    settings_server->enable_new_app_ticket = ini.GetBoolValue("main::general", "new_app_ticket", settings_server->enable_new_app_ticket);

    settings_client->use_gc_token = ini.GetBoolValue("main::general", "gc_token", settings_client->use_gc_token);
    settings_server->use_gc_token = ini.GetBoolValue("main::general", "gc_token", settings_server->use_gc_token);

    settings_client->block_unknown_clients = ini.GetBoolValue("main::general", "block_unknown_clients", settings_client->block_unknown_clients);
    settings_server->block_unknown_clients = ini.GetBoolValue("main::general", "block_unknown_clients", settings_server->block_unknown_clients);

    settings_client->disable_account_avatar = !ini.GetBoolValue("main::general", "enable_account_avatar", !settings_client->disable_account_avatar);
    settings_server->disable_account_avatar = !ini.GetBoolValue("main::general", "enable_account_avatar", !settings_server->disable_account_avatar);

    settings_client->enable_voice_chat = ini.GetBoolValue("main::general", "enable_voice_chat", settings_client->enable_voice_chat);
    settings_server->enable_voice_chat = ini.GetBoolValue("main::general", "enable_voice_chat", settings_server->enable_voice_chat);

    bool steam_deck = ini.GetBoolValue("main::general", "steam_deck", false);

    settings_client->immediate_gameserver_stats = ini.GetBoolValue("main::general", "immediate_gameserver_stats", settings_client->immediate_gameserver_stats);
    settings_server->immediate_gameserver_stats = ini.GetBoolValue("main::general", "immediate_gameserver_stats", settings_server->immediate_gameserver_stats);

    settings_client->matchmaking_server_details_via_source_query = ini.GetBoolValue("main::general", "matchmaking_server_details_via_source_query", settings_client->matchmaking_server_details_via_source_query);
    settings_server->matchmaking_server_details_via_source_query = ini.GetBoolValue("main::general", "matchmaking_server_details_via_source_query", settings_server->matchmaking_server_details_via_source_query);

    settings_client->matchmaking_server_list_always_lan_type = !ini.GetBoolValue("main::general", "matchmaking_server_list_actual_type", !settings_client->matchmaking_server_list_always_lan_type);
    settings_server->matchmaking_server_list_always_lan_type = !ini.GetBoolValue("main::general", "matchmaking_server_list_actual_type", !settings_server->matchmaking_server_list_always_lan_type);

    {
        ESteamHardwareType steam_hardware_type{};
        long steam_hardware_type_long = ini.GetLongValue("main::general", "steam_hardware_type", static_cast<long>(settings_client->steam_hardware_type));
        switch (steam_hardware_type_long) {
        case 0:
            steam_hardware_type = k_ESteamHardwareTypeNone;
            break;
        case 1:
            steam_hardware_type = k_ESteamHardwareTypeSteamDeck;
            break;
        case 2:
            steam_hardware_type = k_ESteamHardwareTypeSteamMachine;
            break;
        case 3:
            steam_hardware_type = k_ESteamHardwareTypeSteamFrame;
            break;

        default:
            steam_hardware_type = k_ESteamHardwareTypeNone;
            break;
        }
        if (steam_hardware_type == k_ESteamHardwareTypeNone && steam_deck) {
            steam_hardware_type = k_ESteamHardwareTypeSteamDeck; // temp compatibility for `steam_deck` option, will be removed eventually
        }
        settings_client->steam_hardware_type = steam_hardware_type;
        settings_server->steam_hardware_type = steam_hardware_type;
    }

    {
        ESteamHardwareDefaultConfig steam_hardware_def_config{};
        long steam_hardware_def_config_long = ini.GetLongValue("main::general", "steam_hardware_default_config", static_cast<long>(settings_client->steam_hardware_def_config));
        switch (steam_hardware_def_config_long) {
        case 0:
            steam_hardware_def_config = k_ESteamHardwareDefaultConfigNone;
            break;
        case 1:
            steam_hardware_def_config = k_ESteamHardwareDefaultConfigLow;
            break;
        case 2:
            steam_hardware_def_config = k_ESteamHardwareDefaultConfigMedium;
            break;
        case 3:
            steam_hardware_def_config = k_ESteamHardwareDefaultConfigHigh;
            break;
        case 4:
            steam_hardware_def_config = k_ESteamHardwareDefaultConfigMax;
            break;
        case 5:
            steam_hardware_def_config = k_ESteamHardwareDefaultConfigSteamDeck;
            break;
        case 6:
            steam_hardware_def_config = k_ESteamHardwareDefaultConfigSteamMachine;
            break;
        case 7:
            steam_hardware_def_config = k_ESteamHardwareDefaultConfigSteamFrame;
            break;

        default:
            steam_hardware_def_config = k_ESteamHardwareDefaultConfigNone;
            break;
        }

        if (steam_hardware_def_config == k_ESteamHardwareDefaultConfigNone) {
            switch (settings_client->steam_hardware_type) {
            case k_ESteamHardwareTypeNone:
                steam_hardware_def_config = k_ESteamHardwareDefaultConfigNone;
                break;
            case k_ESteamHardwareTypeSteamDeck:
                steam_hardware_def_config = k_ESteamHardwareDefaultConfigSteamDeck;
                break;
            case k_ESteamHardwareTypeSteamMachine:
                steam_hardware_def_config = k_ESteamHardwareDefaultConfigSteamMachine;
                break;
            case k_ESteamHardwareTypeSteamFrame:
                steam_hardware_def_config = k_ESteamHardwareDefaultConfigSteamFrame;
                break;

            default:
                steam_hardware_def_config = k_ESteamHardwareDefaultConfigNone;
                break;
            }
        }

        settings_client->steam_hardware_def_config = steam_hardware_def_config;
        settings_server->steam_hardware_def_config = steam_hardware_def_config;
    }

    settings_client->is_under_proton = ini.GetBoolValue("main::general", "is_under_proton", settings_client->is_under_proton);
    settings_server->is_under_proton = ini.GetBoolValue("main::general", "is_under_proton", settings_server->is_under_proton);

    // [main::connectivity]
    settings_client->disable_networking = ini.GetBoolValue("main::connectivity", "disable_networking", settings_client->disable_networking);
    settings_server->disable_networking = ini.GetBoolValue("main::connectivity", "disable_networking", settings_server->disable_networking);

    settings_client->enable_crossapp_messaging = ini.GetBoolValue("main::connectivity", "enable_crossapp_messaging", settings_client->enable_crossapp_messaging);
    settings_server->enable_crossapp_messaging = ini.GetBoolValue("main::connectivity", "enable_crossapp_messaging", settings_server->enable_crossapp_messaging);

    settings_client->disable_sharing_stats_with_gameserver = ini.GetBoolValue("main::connectivity", "disable_sharing_stats_with_gameserver", settings_client->disable_sharing_stats_with_gameserver);
    settings_server->disable_sharing_stats_with_gameserver = ini.GetBoolValue("main::connectivity", "disable_sharing_stats_with_gameserver", settings_server->disable_sharing_stats_with_gameserver);
    
    settings_client->disable_source_query = ini.GetBoolValue("main::connectivity", "disable_source_query", settings_client->disable_source_query);
    settings_server->disable_source_query = ini.GetBoolValue("main::connectivity", "disable_source_query", settings_server->disable_source_query);

    settings_client->share_leaderboards_over_network = ini.GetBoolValue("main::connectivity", "share_leaderboards_over_network", settings_client->share_leaderboards_over_network);
    settings_server->share_leaderboards_over_network = ini.GetBoolValue("main::connectivity", "share_leaderboards_over_network", settings_server->share_leaderboards_over_network);

    settings_client->disable_lobby_creation = ini.GetBoolValue("main::connectivity", "disable_lobby_creation", settings_client->disable_lobby_creation);
    settings_server->disable_lobby_creation = ini.GetBoolValue("main::connectivity", "disable_lobby_creation", settings_server->disable_lobby_creation);

    settings_client->download_steamhttp_requests = ini.GetBoolValue("main::connectivity", "download_steamhttp_requests", settings_client->download_steamhttp_requests);
    settings_server->download_steamhttp_requests = ini.GetBoolValue("main::connectivity", "download_steamhttp_requests", settings_server->download_steamhttp_requests);


    // [main::misc]
    settings_client->achievement_bypass = ini.GetBoolValue("main::misc", "achievements_bypass", settings_client->achievement_bypass);
    settings_server->achievement_bypass = ini.GetBoolValue("main::misc", "achievements_bypass", settings_server->achievement_bypass);

    settings_client->force_steamhttp_success = ini.GetBoolValue("main::misc", "force_steamhttp_success", settings_client->force_steamhttp_success);
    settings_server->force_steamhttp_success = ini.GetBoolValue("main::misc", "force_steamhttp_success", settings_server->force_steamhttp_success);

    settings_client->disable_steamoverlaygameid_env_var = ini.GetBoolValue("main::misc", "disable_steamoverlaygameid_env_var", settings_client->disable_steamoverlaygameid_env_var);
    settings_server->disable_steamoverlaygameid_env_var = ini.GetBoolValue("main::misc", "disable_steamoverlaygameid_env_var", settings_server->disable_steamoverlaygameid_env_var);

    settings_client->enable_builtin_preowned_ids = ini.GetBoolValue("main::misc", "enable_steam_preowned_ids", settings_client->enable_builtin_preowned_ids);
    settings_server->enable_builtin_preowned_ids = ini.GetBoolValue("main::misc", "enable_steam_preowned_ids", settings_server->enable_builtin_preowned_ids);

    settings_client->free_weekend = ini.GetBoolValue("main::misc", "free_weekend", settings_client->free_weekend);
    settings_server->free_weekend = ini.GetBoolValue("main::misc", "free_weekend", settings_server->free_weekend);

    settings_client->use_32bit_inventory_item_ids = ini.GetBoolValue("main::misc", "use_32bit_inventory_item_ids", settings_client->use_32bit_inventory_item_ids);
    settings_server->use_32bit_inventory_item_ids = ini.GetBoolValue("main::misc", "use_32bit_inventory_item_ids", settings_server->use_32bit_inventory_item_ids);

    settings_client->exit_on_unknown_interface = ini.GetBoolValue("main::misc", "exit_on_unknown_interface", settings_client->exit_on_unknown_interface);
    settings_server->exit_on_unknown_interface = ini.GetBoolValue("main::misc", "exit_on_unknown_interface", settings_server->exit_on_unknown_interface);

    settings_client->auto_inject_specialk = ini.GetBoolValue("overlay::specialk", "auto_inject_specialk", settings_client->auto_inject_specialk);
    settings_server->auto_inject_specialk = ini.GetBoolValue("overlay::specialk", "auto_inject_specialk", settings_server->auto_inject_specialk);

    settings_client->disable_specialk_notification = ini.GetBoolValue("overlay::specialk", "disable_specialk_notification", settings_client->disable_specialk_notification);
    settings_server->disable_specialk_notification = ini.GetBoolValue("overlay::specialk", "disable_specialk_notification", settings_server->disable_specialk_notification);

    settings_client->disable_reshade_banner = ini.GetBoolValue("overlay::reshade", "disable_reshade_banner", settings_client->disable_reshade_banner);
    settings_server->disable_reshade_banner = ini.GetBoolValue("overlay::reshade", "disable_reshade_banner", settings_server->disable_reshade_banner);

    settings_client->warn_tool_conflicts = ini.GetBoolValue("overlay::misc", "warn_tool_conflicts", settings_client->warn_tool_conflicts);
    settings_server->warn_tool_conflicts = ini.GetBoolValue("overlay::misc", "warn_tool_conflicts", settings_server->warn_tool_conflicts);

    {
        const char *val = ini.GetValue("overlay::specialk", "specialk_install_path");
        if (val && val[0]) {
            settings_client->specialk_install_path = val;
            settings_server->specialk_install_path = val;
        }
    }

    {
        long dur = ini.GetLongValue("overlay::specialk", "specialk_service_duration", settings_client->specialk_service_duration);
        if (dur >= 0) {
            settings_client->specialk_service_duration = static_cast<unsigned>(dur);
            settings_server->specialk_service_duration = static_cast<unsigned>(dur);
        }
    }
}

// [main::stats]
static void parse_stats_features(class Settings *settings_client, class Settings *settings_server)
{
    settings_client->disable_leaderboards_create_unknown = ini.GetBoolValue("main::stats", "disable_leaderboards_create_unknown", settings_client->disable_leaderboards_create_unknown);
    settings_server->disable_leaderboards_create_unknown = ini.GetBoolValue("main::stats", "disable_leaderboards_create_unknown", settings_server->disable_leaderboards_create_unknown);

    settings_client->allow_unknown_stats = ini.GetBoolValue("main::stats", "allow_unknown_stats", settings_client->allow_unknown_stats);
    settings_server->allow_unknown_stats = ini.GetBoolValue("main::stats", "allow_unknown_stats", settings_server->allow_unknown_stats);

    settings_client->stat_achievement_progress_functionality = ini.GetBoolValue("main::stats", "stat_achievement_progress_functionality", settings_client->stat_achievement_progress_functionality);
    settings_server->stat_achievement_progress_functionality = ini.GetBoolValue("main::stats", "stat_achievement_progress_functionality", settings_server->stat_achievement_progress_functionality);

    settings_client->save_only_higher_stat_achievement_progress = ini.GetBoolValue("main::stats", "save_only_higher_stat_achievement_progress", settings_client->save_only_higher_stat_achievement_progress);
    settings_server->save_only_higher_stat_achievement_progress = ini.GetBoolValue("main::stats", "save_only_higher_stat_achievement_progress", settings_server->save_only_higher_stat_achievement_progress);

    {
        long val_client = ini.GetLongValue("main::stats", "paginated_achievements_icons", settings_client->paginated_achievements_icons);
        settings_client->paginated_achievements_icons = static_cast<int>(val_client);

        long val_server = ini.GetLongValue("main::stats", "paginated_achievements_icons", settings_server->paginated_achievements_icons);
        settings_server->paginated_achievements_icons = static_cast<int>(val_server);
    }

    settings_client->record_playtime = ini.GetBoolValue("main::stats", "record_playtime", settings_client->record_playtime);
    settings_server->record_playtime = ini.GetBoolValue("main::stats", "record_playtime", settings_server->record_playtime);

    {
        long ttl_client = ini.GetLongValue("main::stats", "achievements_cache_ttl", (long)settings_client->achievements_cache_ttl);
        if (ttl_client > 0) settings_client->achievements_cache_ttl = static_cast<uint32>(ttl_client);
        long ttl_server = ini.GetLongValue("main::stats", "achievements_cache_ttl", (long)settings_server->achievements_cache_ttl);
        if (ttl_server > 0) settings_server->achievements_cache_ttl = static_cast<uint32>(ttl_server);
    }

    // write-control flags for JSON/file output
    settings_client->no_write_schema_achievements_json = ini.GetBoolValue("main::stats", "no_write_schema_achievements_json", settings_client->no_write_schema_achievements_json);
    settings_server->no_write_schema_achievements_json = ini.GetBoolValue("main::stats", "no_write_schema_achievements_json", settings_server->no_write_schema_achievements_json);

    settings_client->no_write_schema_stats_json = ini.GetBoolValue("main::stats", "no_write_schema_stats_json", settings_client->no_write_schema_stats_json);
    settings_server->no_write_schema_stats_json = ini.GetBoolValue("main::stats", "no_write_schema_stats_json", settings_server->no_write_schema_stats_json);

    settings_client->no_write_user_achievements_json = ini.GetBoolValue("main::stats", "no_write_user_achievements_json", settings_client->no_write_user_achievements_json);
    settings_server->no_write_user_achievements_json = ini.GetBoolValue("main::stats", "no_write_user_achievements_json", settings_server->no_write_user_achievements_json);
    settings_client->no_write_user_stats_json = ini.GetBoolValue("main::stats", "no_write_user_stats_json", settings_client->no_write_user_stats_json);
    settings_server->no_write_user_stats_json = ini.GetBoolValue("main::stats", "no_write_user_stats_json", settings_server->no_write_user_stats_json);

    settings_client->no_write_user_stats_files = ini.GetBoolValue("main::stats", "no_write_user_stats_files", settings_client->no_write_user_stats_files);
    settings_server->no_write_user_stats_files = ini.GetBoolValue("main::stats", "no_write_user_stats_files", settings_server->no_write_user_stats_files);
    
    settings_client->pause_total_when_unfocused = ini.GetBoolValue("main::stats", "pause_total_when_unfocused", settings_client->pause_total_when_unfocused);
    settings_server->pause_total_when_unfocused = ini.GetBoolValue("main::stats", "pause_total_when_unfocused", settings_server->pause_total_when_unfocused);
    settings_client->pause_session_when_unfocused = ini.GetBoolValue("main::stats", "pause_session_when_unfocused", settings_client->pause_session_when_unfocused);
    settings_server->pause_session_when_unfocused = ini.GetBoolValue("main::stats", "pause_session_when_unfocused", settings_server->pause_session_when_unfocused);
}



static std::map<SettingsItf, std::string> old_itfs_map{};

static bool try_parse_old_steam_interfaces_file(std::string interfaces_path)
{
    std::ifstream input( std::filesystem::u8path(interfaces_path) );
    if (!input.is_open()) return false;

    PRINT_DEBUG("Trying to parse old steam interfaces from '%s'", interfaces_path.c_str());
    for( std::string line; std::getline( input, line ); ) {
        line.erase(std::remove(line.begin(), line.end(), ' '), line.end());
        line.erase(std::remove(line.begin(), line.end(), '\n'), line.end());
        line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
        line.erase(std::remove(line.begin(), line.end(), '\t'), line.end());
        PRINT_DEBUG("  valid line: |%s|", line.c_str());

#define OLD_ITF_LINE(istr, itype) {                 \
    if (line.find(istr) != std::string::npos) {     \
        old_itfs_map[itype] = line;                 \
        continue;                                   \
    }                                               \
}

        OLD_ITF_LINE("SteamClient", SettingsItf::CLIENT);

        // NOTE: you must try to read the one with the most characters first
        OLD_ITF_LINE("SteamGameServerStats", SettingsItf::GAMESERVER_STATS);
        OLD_ITF_LINE("SteamGameServer", SettingsItf::GAMESERVER);

        // NOTE: you must try to read the one with the most characters first
        OLD_ITF_LINE("SteamMatchMakingServers", SettingsItf::MATCHMAKING_SERVERS);
        OLD_ITF_LINE("SteamMatchMaking", SettingsItf::MATCHMAKING);

        OLD_ITF_LINE("SteamUser", SettingsItf::USER);
        OLD_ITF_LINE("SteamFriends", SettingsItf::FRIENDS);
        OLD_ITF_LINE("SteamUtils", SettingsItf::UTILS);
        OLD_ITF_LINE("STEAMUSERSTATS_INTERFACE_VERSION", SettingsItf::USER_STATS);
        OLD_ITF_LINE("STEAMAPPS_INTERFACE_VERSION", SettingsItf::APPS);
        OLD_ITF_LINE("SteamApps", SettingsItf::APPS);
        OLD_ITF_LINE("SteamNetworking", SettingsItf::NETWORKING);
        OLD_ITF_LINE("STEAMREMOTESTORAGE_INTERFACE_VERSION", SettingsItf::REMOTE_STORAGE);
        OLD_ITF_LINE("STEAMSCREENSHOTS_INTERFACE_VERSION", SettingsItf::SCREENSHOTS);
        OLD_ITF_LINE("STEAMHTTP_INTERFACE_VERSION", SettingsItf::HTTP);
        OLD_ITF_LINE("STEAMUNIFIEDMESSAGES_INTERFACE_VERSION", SettingsItf::UNIFIED_MESSAGES);

        OLD_ITF_LINE("STEAMCONTROLLER_INTERFACE_VERSION", SettingsItf::CONTROLLER);
        OLD_ITF_LINE("SteamController", SettingsItf::CONTROLLER);

        OLD_ITF_LINE("STEAMUGC_INTERFACE_VERSION", SettingsItf::UGC);
        OLD_ITF_LINE("STEAMAPPLIST_INTERFACE_VERSION", SettingsItf::APPLIST);
        OLD_ITF_LINE("STEAMMUSIC_INTERFACE_VERSION", SettingsItf::MUSIC);
        OLD_ITF_LINE("STEAMMUSICREMOTE_INTERFACE_VERSION", SettingsItf::MUSIC_REMOTE);
        OLD_ITF_LINE("STEAMHTMLSURFACE_INTERFACE_VERSION", SettingsItf::HTML_SURFACE);
        OLD_ITF_LINE("STEAMINVENTORY_INTERFACE", SettingsItf::INVENTORY);
        OLD_ITF_LINE("STEAMVIDEO_INTERFACE", SettingsItf::VIDEO);
        OLD_ITF_LINE("SteamMasterServerUpdater", SettingsItf::MASTERSERVER_UPDATER);

#undef OLD_ITF_LINE

        PRINT_DEBUG("  NOT REPLACED |%s|", line.c_str());
    }

    return true;
}

static void parse_old_steam_interfaces()
{
    if (!try_parse_old_steam_interfaces_file(Local_Storage::get_game_settings_path() + "steam_interfaces.txt") &&
        !try_parse_old_steam_interfaces_file(Local_Storage::get_program_path() + "steam_interfaces.txt")) {
        PRINT_DEBUG("Couldn't load steam_interfaces.txt");
    }
}

static void load_all_config_settings()
{
    static std::recursive_mutex ini_mtx{};
    static bool loaded = false;
    
    std::lock_guard lck(ini_mtx);
    if (loaded) return;
    loaded = true;

    constexpr const static char* config_files[] = {
        config_ini_app,
        config_ini_main,
        config_ini_overlay,
        config_ini_user,
    };

    ini.SetUnicode();
    ini.SetSpaces(false);

    // we have to load the local one first, since it might change base saves_folder_name
    {
        CSimpleIniA local_ini{};
        local_ini.SetUnicode();

        for (const auto &config_file : config_files) {
            std::ifstream local_ini_file( std::filesystem::u8path(Local_Storage::get_game_settings_path() + config_file), std::ios::binary | std::ios::in);
            if (!local_ini_file.is_open()) continue;

            auto err = local_ini.LoadData(local_ini_file);
            local_ini_file.close();
            PRINT_DEBUG("result of parsing ini in local settings '%s' %i (success == 0)", config_file, (int)err);
            if (err == SI_OK) {
                merge_ini(local_ini);
            }
        }
        
        std::string saves_folder_name(common_helpers::string_strip(Settings::sanitize(local_ini.GetValue("user::saves", "saves_folder_name", ""))));
        if (saves_folder_name.size()) {
            Local_Storage::set_saves_folder_name(saves_folder_name);
            PRINT_DEBUG("changed base folder for save data to '%s'", saves_folder_name.c_str());
        }
    }

    std::string local_save_folder{};
    if (parse_local_save(local_save_folder) && local_save_folder.size()) {
        CSimpleIniA local_ini{};
        local_ini.SetUnicode();

        for (const auto &config_file : config_files) {
            std::ifstream local_ini_file( std::filesystem::u8path(local_save_folder + Local_Storage::settings_storage_folder + PATH_SEPARATOR + config_file), std::ios::binary | std::ios::in);
            if (!local_ini_file.is_open()) continue;

            auto err = local_ini.LoadData(local_ini_file);
            local_ini_file.close();
            PRINT_DEBUG("result of parsing ini in local save '%s' %i (success == 0)", config_file, (int)err);
            if (err == SI_OK) {
                merge_ini(local_ini, true);
            }
        }
        
        std::string saves_folder_name(common_helpers::string_strip(Settings::sanitize(local_ini.GetValue("user::saves", "saves_folder_name", ""))));
        if (saves_folder_name.size()) {
            Local_Storage::set_saves_folder_name(saves_folder_name);
            PRINT_DEBUG("changed base folder for save data to '%s'", saves_folder_name.c_str());
        }
        
        PRINT_DEBUG("global settings will be ignored since local save is being used");

    } else { // only read global folder if we're not using local save
        CSimpleIniA global_ini{};
        global_ini.SetUnicode();
        
        // now we can access get_user_appdata_path() which might have been changed by the above code
        for (const auto &config_file : config_files) {
            std::ifstream ini_file( std::filesystem::u8path(Local_Storage::get_user_appdata_path() + Local_Storage::settings_storage_folder + PATH_SEPARATOR + config_file), std::ios::binary | std::ios::in);
            if (!ini_file.is_open()) continue;
            
            auto err = global_ini.LoadData(ini_file);
            ini_file.close();
            PRINT_DEBUG("result of parsing global ini '%s' %i (success == 0)", config_file, (int)err);
            
            if (err == SI_OK) {
                merge_ini(global_ini);
            }
        }
    }

    parse_old_steam_interfaces();

#ifndef EMU_RELEASE_BUILD
    // dump the final ini file
    {
        PRINT_DEBUG("final ini start ---------");
        std::list<CSimpleIniA::Entry> sections{};
        ini.GetAllSections(sections);
        for (auto const &sec : sections) {
            PRINT_DEBUG("[%s]", sec.pItem);
            std::list<CSimpleIniA::Entry> keys{};
            ini.GetAllKeys(sec.pItem, keys);
            for (auto const &key : keys) {
                std::list<CSimpleIniA::Entry> vals{};
                ini.GetAllValues(sec.pItem, key.pItem, vals);
                for (const auto &val : vals) {
                    PRINT_DEBUG("%s=%s", key.pItem, val.pItem);
                }
            }
            PRINT_DEBUG("");
        }
        PRINT_DEBUG("final ini end *********");
    }
#endif // EMU_RELEASE_BUILD

    reset_LastError();

}


uint32 create_localstorage_settings(Settings **settings_client_out, Settings **settings_server_out, Local_Storage **local_storage_out)
{
    PRINT_DEBUG("start ----------");

    load_all_config_settings();

#if defined(EMU_BUILD_STRING)
    PRINT_DEBUG("emu build '%s'", EXPAND_AS_STR(EMU_BUILD_STRING));
#else
    PRINT_DEBUG("<unspecified emu build>");
#endif

    parse_crash_printer_location();

    const std::string program_path(Local_Storage::get_program_path());
    const std::string steam_settings_path(Local_Storage::get_game_settings_path());
    
    std::string save_path(Local_Storage::get_user_appdata_path());
    bool local_save = parse_local_save(save_path);
    PRINT_DEBUG("program path: '%s', base path for saves: '%s'", program_path.c_str(), save_path.c_str());

    Local_Storage *local_storage = new Local_Storage(save_path);
    PRINT_DEBUG("global settings path: '%s'", local_storage->get_global_settings_path().c_str());
    uint32 appid = parse_steam_app_id(program_path);
    local_storage->setAppId(appid);

    // Custom broadcasts
    std::set<IP_PORT> custom_broadcasts{};
    load_custom_broadcasts(local_storage->get_global_settings_path(), custom_broadcasts);
    load_custom_broadcasts(steam_settings_path, custom_broadcasts);

    // Listen port
    uint16 port = parse_listen_port(local_storage);
    // Acount name
    std::string name(parse_account_name(local_storage));
    // Steam ID
    CSteamID user_id = parse_user_steam_id(local_storage);
    
    // Alt Steam ID for savegame system
    CSteamID alt_steamid = parse_alt_steam_id(local_storage);
    uint32 alt_steamid_count = parse_alt_steamid_count(local_storage);

    // Language
    std::string requested_language(parse_current_language(local_storage));
    std::string language = requested_language; // creating a copy for the game language
    
    // Supported languages
    std::set<std::string> supported_languages(parse_supported_languages(local_storage, language));

    bool steam_offline_mode = ini.GetBoolValue("main::connectivity", "offline", false);
    if (steam_offline_mode) {
        PRINT_DEBUG("setting emu to offline mode");
    }
    Settings *settings_client = new Settings(user_id, CGameID(appid), name, language, steam_offline_mode);
    Settings *settings_server = new Settings(generate_steam_id_server(), CGameID(appid), name, language, true); // server starts logged out

    settings_client->alt_steamid = alt_steamid;
    settings_client->alt_steamid_count = alt_steamid_count;
    settings_server->alt_steamid = alt_steamid;
    settings_server->alt_steamid_count = alt_steamid_count;

    // listen port
    settings_client->set_port(port);
    settings_server->set_port(port);
    // Default the overlay language to the original requested game language; configs.overlay.ini can override it later.
    settings_client->set_overlay_language(requested_language.c_str());
    settings_server->set_overlay_language(requested_language.c_str());
    // broadcasts list
    settings_client->custom_broadcasts = custom_broadcasts;
    settings_server->custom_broadcasts = custom_broadcasts;
    // overlay warning for local save
    settings_client->overlay_warn_local_save = local_save;
    settings_server->overlay_warn_local_save = local_save;
    // supported languages list
    settings_client->set_supported_languages(supported_languages);
    settings_server->set_supported_languages(supported_languages);

    parse_purchase_date(settings_client, settings_server);

    parse_simple_features(settings_client, settings_server);
    parse_stats_features(settings_client, settings_server);

    parse_dlc(settings_client, settings_server);
    parse_installed_app_Ids(settings_client, settings_server);
    parse_app_paths(settings_client, settings_server, program_path);
    parse_purchased_keys(settings_client, settings_server);

    try_gen_settings_from_schema_bin(settings_client, settings_server);
    parse_leaderboards(settings_client, settings_server);
    parse_stats(settings_client, settings_server, local_storage);
    parse_depots(settings_client, settings_server);
    parse_subscribed_groups(settings_client, settings_server);
    load_subscribed_groups_clans(local_storage->get_global_settings_path(), settings_client, settings_server);
    load_subscribed_groups_clans(steam_settings_path, settings_client, settings_server);

    parse_mods_folder(settings_client, settings_server, local_storage);
    load_gamecontroller_settings(settings_client);
    parse_controller_config(settings_client);
    parse_auto_accept_invite(settings_client, settings_server);
    parse_auto_send_invite(settings_client, settings_server);
    parse_ip_country(local_storage, settings_client, settings_server);

    parse_encrypted_app_ticket(settings_client, settings_server);
    
    // try local "steam_settings" then saves path, on second trial force load defaults
    if (!parse_branches_file(steam_settings_path, false, settings_client, settings_server, local_storage)) {
        parse_branches_file(local_storage->get_global_settings_path(), true, settings_client, settings_server, local_storage);
    }

    parse_overlay_general_config(settings_client, settings_server);
    parse_overlay_hotkeys(settings_client, settings_server);
    load_overlay_appearance(settings_client, settings_server, local_storage);
    parse_steam_game_stats_reports_dir(settings_client, settings_server);
    parse_cloud_save(&ini, settings_client, settings_server, local_storage);

    *settings_client_out = settings_client;
    *settings_server_out = settings_server;
    *local_storage_out = local_storage;

    PRINT_DEBUG("end *********");
    reset_LastError();
    return appid;
}

void save_global_settings(class Local_Storage *local_storage, const char *name, const char *overlay_language,
    const Overlay_Appearance& overlay_appearance)
{
    save_global_ini_value(
        local_storage,
        config_ini_user,
        "user::general", "account_name", IniValue(name),
        "user account name"
    );

    save_global_ini_value(
        local_storage,
        config_ini_overlay,
        "overlay::general", "language", IniValue(overlay_language),
        "language used by the overlay UI only; the game language is 'language' in configs.user.ini"
    );

    static const char* swapchain_override_names[] = {
        "auto", "linear_hdr", "hdr10_pq", "srgb_rtv", "sdr", "hlg"
    };
    const auto override_index = static_cast<size_t>(overlay_appearance.swapchain_override);
    const char* swapchain_override = override_index < sizeof(swapchain_override_names) / sizeof(swapchain_override_names[0])
        ? swapchain_override_names[override_index]
        : swapchain_override_names[0];
    save_global_ini_value(
        local_storage,
        config_ini_user,
        "overlay::appearance", "Swapchain_Override", IniValue(swapchain_override),
        "auto, linear_hdr, hdr10_pq, srgb_rtv, sdr, or hlg"
    );
    save_global_ini_value(
        local_storage,
        config_ini_user,
        "overlay::appearance", "SDR_White_Nits", IniValue(static_cast<long>(overlay_appearance.sdr_white_nits)),
        "0 uses the OS value when available, otherwise 80 nits; manual range is 80-1000"
    );
    save_global_ini_value(
        local_storage,
        config_ini_user,
        "overlay::appearance", "HLG_Peak_Nits", IniValue(static_cast<long>(overlay_appearance.hlg_peak_nits)),
        "assumed HLG display peak in nits (400-10000)"
    );

    char image_brightness[32];
    char image_contrast[32];
    char image_gamma_adjust[32];
    snprintf(image_brightness, sizeof(image_brightness), "%.4f", overlay_appearance.image_brightness);
    snprintf(image_contrast, sizeof(image_contrast), "%.4f", overlay_appearance.image_contrast);
    snprintf(image_gamma_adjust, sizeof(image_gamma_adjust), "%.4f", overlay_appearance.image_gamma_adjust);
    save_global_ini_value(
        local_storage,
        config_ini_user,
        "overlay::appearance", "Image_Brightness", IniValue(image_brightness),
        "linear RGB multiplier for overlay images (0.1-4.0)"
    );
    save_global_ini_value(
        local_storage,
        config_ini_user,
        "overlay::appearance", "Image_Contrast", IniValue(image_contrast),
        "contrast around mid-grey for overlay images (0.1-4.0)"
    );
    save_global_ini_value(
        local_storage,
        config_ini_user,
        "overlay::appearance", "Image_Gamma_Adjust", IniValue(image_gamma_adjust),
        "power-curve gamma for overlay images (0.1-4.0)"
    );
}

bool settings_disable_lan_only()
{
    load_all_config_settings();
    return ini.GetBoolValue("main::connectivity", "disable_lan_only", false);
}

const std::map<SettingsItf, std::string>& settings_old_interfaces()
{
    load_all_config_settings();
    return old_itfs_map;
}
