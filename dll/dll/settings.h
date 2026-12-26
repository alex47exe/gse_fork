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

#ifndef SETTINGS_INCLUDE_H
#define SETTINGS_INCLUDE_H

#include "base.h"

struct IP_PORT;

struct DLC_entry {
    AppId_t appID{};
    std::string name{};
    bool available{};
};

struct Mod_entry {
    PublishedFileId_t id{};
    std::string title{};
    std::string path{};

    std::string previewURL{};
    EWorkshopFileType fileType{};
    std::string description{};
    uint64 steamIDOwner{};
    uint32 timeCreated{};
    uint32 timeUpdated{};
    uint32 timeAddedToUserList{};
    ERemoteStoragePublishedFileVisibility visibility{};
    bool banned = false;
    bool acceptedForUse{};
    bool tagsTruncated{};
    std::string tags{};

    // file/url information
    UGCHandle_t handleFile = generate_file_handle();
    UGCHandle_t handlePreviewFile = generate_file_handle();

    std::string primaryFileName{};
    int32 primaryFileSize{};
    std::string previewFileName{};
    int32 previewFileSize{};

    uint64 total_files_sizes{}; // added in sdk 1.60, "Total size of all files (non-legacy), excluding the preview file"
    std::string min_game_branch{}; // added in sdk 1.60
    std::string max_game_branch{}; // added in sdk 1.60
    std::string metadata{};

    std::string workshopItemURL{};

    // voting information
    uint32 votesUp{};
    uint32 votesDown{};
    float score{};

    // collection details
    uint32 numChildren{}; // TODO
    
private:
    UGCHandle_t generate_file_handle() {
        static UGCHandle_t val = 0;

        ++val;
        if (val == 0 || val == k_UGCHandleInvalid) val = 1;
        
        return val;
    }

};

struct Leaderboard_config {
    enum ELeaderboardSortMethod sort_method{};
    enum ELeaderboardDisplayType display_type{};
};

struct Stat_config {
    StatInfo::Stat_Type type{};
    union {
        float default_value_float;
        int32 default_value_int;
    };
    union {
        double global_value_double;
        int64 global_value_int64;
    };
};

struct Image_Data {
    uint32 width{};
    uint32 height{};
    std::string data{};
};

struct Controller_Settings {
    std::map<std::string, std::map<std::string, std::pair<std::set<std::string>, std::string>>> action_sets{};
    std::map<std::string, std::string> action_set_layer_parents{};
    std::map<std::string, std::map<std::string, std::pair<std::set<std::string>, std::string>>> action_set_layers{};
    std::string controller_type_override{};
    bool enabled{};
};

struct Group_Clans {
    CSteamID id{};
    std::string name{};
    std::string tag{};
};

struct Overlay_Appearance {
    enum NotificationPosition {
        top_left, top_center, top_right,
        bot_left, bot_center, bot_right,
    };

    constexpr const static NotificationPosition default_pos = NotificationPosition::top_right;

    std::string font_override{}; // path to a custom user-provided TTF font
    std::string font_override_ach_title{}; // path to custom font for achievement title
    std::string font_override_ach_desc{}; // path to custom font for achievement description
    float font_size = 16.0f;
    float font_size_fps = 0.0f;
    float font_size_ach_title = 0.0f;
    float font_size_ach_desc = 0.0f;
    bool font_ach_title_bold = false;
    // 0 = auto-scale based on the game's window resolution relative to 1600x900
    // >0 = manual UI scale multiplier
    float ui_scale = 0.0f;
    
    float icon_size = 64.0f;

    float font_glyph_extra_spacing_x = 1.0f;
    float font_glyph_extra_spacing_y = 0.0f;

    float notification_r = 0.12f;
    float notification_g = 0.14f;
    float notification_b = 0.21f;
    float notification_a = 1.0f;

    float notification_rounding = 10.0f; // corners roundness for all notifications
    float notification_margin_x = 5.0f; // horizontal margin
    float notification_margin_y = 5.0f; // vertical margin
    
    uint32 notification_animation = 350; // sliding animation duration (millisec)
    uint32 notification_duration_progress = 6000; // achievement progress indication duration (millisec)
    uint32 notification_duration_achievement = 7000; // achievement unlocked duration (millisec)
    uint32 notification_duration_invitation = 8000; // friend invitation duration (millisec)
    uint32 notification_duration_chat = 4000; // sliding animation duration duration (millisec)
    uint32 notification_duration_screenshot = 1000; // screenshot saved duration (millisec)

    std::string ach_unlock_datetime_format = "%Y/%m/%d - %H:%M:%S";
    std::string screenshot_datetime_format = "%Y/%m/%d - %H:%M:%S";
    bool show_notification_history = false;
    bool show_achievement_list = false;
    bool unlocked_expanded = true;
    bool locked_expanded = false;
    bool show_playtime_in_user_info = false;
    
    float background_r = 0.12f;
    float background_g = 0.11f;
    float background_b = 0.11f;
    float background_a = 0.55f;

    float element_r = 0.30f;
    float element_g = 0.32f;
    float element_b = 0.40f;
    float element_a = 1.0f;

    float element_hovered_r = 0.278f;
    float element_hovered_g = 0.393f;
    float element_hovered_b = 0.602f;
    float element_hovered_a = 1.0f;

    float element_active_r = -1.0f;
    float element_active_g = -1.0f;
    float element_active_b = -1.0f;
    float element_active_a = -1.0f;

    float stats_background_r = 0.0f;
    float stats_background_g = 0.0f;
    float stats_background_b = 0.0f;
    float stats_background_a = 0.6f;

    float stats_text_r = 0.8f;
    float stats_text_g = 0.7f;
    float stats_text_b = 0.0f;
    float stats_text_a = 1.0f;

    NotificationPosition ach_earned_pos = NotificationPosition::bot_right; // achievement earned
    NotificationPosition invite_pos = default_pos; // lobby/game invitation
    NotificationPosition chat_msg_pos = NotificationPosition::top_center; // chat message from a friend

    // Controls decoding of image textures. UI vertex colors use the detected output
    // transfer independently, even when image decoding is disabled.
    //   auto = use backend color-space metadata, then format fallback.
    //   on   = force decoding for a known HDR output; unknown output assumes linear HDR.
    //   off  = preserve the original image texture values.
    enum class SrgbDecode { Auto, On, Off };
    SrgbDecode image_gamma = SrgbDecode::Auto;

    // Manual override for the detected swap chain colour space.
    // Useful when auto-detection produces the wrong result (e.g. OpenGL with GL_FRAMEBUFFER_SRGB,
    // or a game that creates an SDR swap chain but applies its own HDR tone-mapping shader).
    //   auto       = rely on backend metadata, then screenshot-format fallback (default).
    //   linear_hdr = force scRGB / FP16 / linear treatment  (sRGB→linear + SDR-white scale).
    //   hdr10_pq   = force HDR10 PQ (ST.2084) treatment     (sRGB→linear→PQ encode).
    //   hlg        = force HLG treatment using configured SDR white and HLG peak luminance.
    //   srgb_rtv   = force _SRGB back-buffer treatment      (sRGB→linear, hw re-encodes).
    //   sdr        = force standard SDR UNORM.
    enum class SwapchainOverride { Auto, LinearHDR, HDR10PQ, SrgbRTV, SDR, HLG };
    SwapchainOverride swapchain_override = SwapchainOverride::Auto;

    // SDR reference white in nits. Zero uses the OS-reported value when available,
    // otherwise 80 nits. HLG peak is the display peak assumed by the HLG OOTF inverse.
    int sdr_white_nits = 0;
    int hlg_peak_nits = 1000;

    // Per-image colour adjustments applied at texture upload time.
    // Brightness: linear multiplier (1.0 = unchanged).
    // Contrast: expansion/compression around 0.5 in linear space (1.0 = unchanged).
    // Gamma: power curve exponent applied in linear space (1.0 = unchanged).
    float image_brightness = 1.0f;
    float image_contrast   = 1.0f;
    float image_gamma_adjust = 1.0f;

    static NotificationPosition translate_notification_position(const std::string &str);
};

struct Branch_Info {
    std::string name{};
    std::string description{};
    bool branch_protected = false;
    EBetaBranchFlags flags = EBetaBranchFlags::k_EBetaBranch_None;
    uint32 build_id = 10; // not sure if 0 as an initial value is a good idea
    uint32 time_updated_epoch = (uint32)std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    
    // may be changed by the game, I assume only 1 branch should be active
    // added in sdk 1.60 and currently unused
    bool active = false;
};

class Settings {
private:
    CSteamID steam_id{}; // user id
    CGameID game_id{};

    std::chrono::system_clock::time_point purchase_date{};

    std::string name{};
    std::string language{}; // default "english"
    std::string overlay_language{}; // for overlay language
    CSteamID lobby_id = k_steamIDNil;

    bool offline = false;
    uint16 port{}; // Listen port, default 47584

    bool unlockAllDLCs = true;
    std::vector<struct DLC_entry> DLCs{};
    
    //installed app ids, Steam_Apps::BIsAppInstalled()
    bool assume_any_app_installed = true;
    std::set<AppId_t> installed_app_ids{};

    std::map<AppId_t, std::string> app_paths{};
    std::map<AppId_t, std::string> purchased_keys{};
    std::vector<struct Mod_entry> mods{};
    std::map<std::string, Leaderboard_config> leaderboards{};
    std::map<std::string, Stat_config> stats{};

    std::map<size_t, struct Image_Data> images{};

    //supported languages
    std::set<std::string> supported_languages_set{};
    std::string supported_languages{};

public:
    constexpr const static int INVALID_IMAGE_HANDLE = 0;
    constexpr const static int UNLOADED_IMAGE_HANDLE = -1;
    static uint32 global_steamid_call_count;

    // Alt steamId for Denuvo / AccountId protected saves.
    CSteamID alt_steamid{};
    uint32 alt_steamid_count = 0;
    
    // Custom encrypted app ticket for Denuvo games.
    std::vector<uint8_t> customEncryptedAppTicket{};

    //Depots
    std::vector<DepotId_t> depots{};

    //custom broadcasts
    std::set<IP_PORT> custom_broadcasts{};

    //networking
    bool disable_networking = false;

    // allow friend messages (chat, avatars) to reach friends on different appids
    bool enable_crossapp_messaging = true;

    //gameserver source query
    bool disable_source_query = false;

    //matchmaking server list & server details
    bool matchmaking_server_list_always_lan_type = true;
    bool matchmaking_server_details_via_source_query = false;

    //make lobby creation fail in the matchmaking interface
    bool disable_lobby_creation = false;

    //steamhttp external download support
    bool download_steamhttp_requests = false;
    bool force_steamhttp_success = false;
    
    // gracefully return nullptr for unknown interface versions instead of crashing
    // enabled automatically when third-party injectors (e.g. Special K) are detected
    bool exit_on_unknown_interface = true;

    // automatically start Special K injection service if SKIF is running
    // waits for SK to inject before continuing initialization
    bool auto_inject_specialk = false;

    // path to SKIF.exe for auto-injection when SKIF is not already running
    // if empty, the emu will try to find SKIF in the default install location
    std::string specialk_install_path{};

    // how long the SK injection service stays running (in seconds)
    // 0 = use Temp mode (auto-stop after first successful injection)
    // >0 = keep service running for this many seconds then stop (for games with launchers)
    unsigned specialk_service_duration = 0;

    // disable ReShade startup banner (writes ShowStartupBanner=0 to ReShade.ini in game dir)
    bool disable_reshade_banner = false;

    // warn the user at startup when the detected third-party tools are known to be
    // incompatible with each other (rule table + sources in dll/known_tools.h)
    bool warn_tool_conflicts = true;

    // disable Special K startup notification (writes Silent=true to per-game SpecialK.ini)
    bool disable_specialk_notification = false;

    // use new app_ticket auth instead of old one
    bool enable_new_app_ticket = true;
    // can use GC token for generation
    bool use_gc_token = true;
    // block connections from clients with unknown auth ticket
    bool block_unknown_clients = false;

    // allow stats not defined by the user?
    bool allow_unknown_stats = false;

    //whether to enable the functionality which reports an achievement progress for stats that are tied to achievements
    // only used internally for a stat that's tied to an achievement, the normal achievement progress requests made by the game are not impacted
    bool stat_achievement_progress_functionality = true;
    // when a stat that's tied to an achievement gets a new value, should the emu save that progress only if it's higher?
    // the stat itself is always saved regardless of that flag, only affects the achievement progress
    bool save_only_higher_stat_achievement_progress = true;
    // the emulator loads the achievements icons is memory mainly for `ISteamUserStats::GetAchievementIcon()`
    // this defines how many icons to load each iteration when the periodic callback in `Steam_User_Stats` is triggered
    // or when the app calls `SteamAPI_RunCallbacks()`
    // -1 == functionality disabled
    // 0  == load icons only when they're requested
    // >0 == load icons in the background as mentioned above
    int paginated_achievements_icons = 10;

    // cache TTL for Steam global achievement percentages and SteamHunters data (seconds, default 1 day)
    uint32 achievements_cache_ttl = 86400;

    // write control: skip generating steam_settings JSON files from schema bin
    bool no_write_schema_achievements_json = false; // don't write steam_settings/achievements.json
    bool no_write_schema_stats_json = false;        // don't write steam_settings/stats.json
    // write control: skip writing user save-state files (UGS bin is used as primary store)
    bool no_write_user_achievements_json = false;   // don't write save/achievements.json
    bool no_write_user_stats_json = false;          // don't write save/user_stats.json
    bool no_write_user_stats_files = false;         // legacy: no longer writes any individual files; kept for compatibility

    // schema data cache: populated when schema bin is parsed; used as fallback when JSON files are absent
    std::string schema_achievements_json_str{}; // raw JSON string of parsed achievements schema
    std::string schema_stats_json_str{};        // raw JSON string of parsed stats schema
    std::string schema_achievement_groups_json_str{}; // raw JSON string of parsed native achievement groups

    static constexpr const char *achievements_sets_file = "achievements.sets.json";
    static constexpr const char *achievements_sh_file = "achievements.sh.json";

    // whether to record playtime
    bool record_playtime = false;

    // pause total / session playtime when the game window loses focus (ALT+TAB)
    bool pause_total_when_unfocused = false;
    bool pause_session_when_unfocused = false;

    // bypass to make SetAchievement() always return true, prevent some games from breaking
    bool achievement_bypass = false;

    bool disable_account_avatar = true;

    // setting this env var conflicts with Steam Input
    bool disable_steamoverlaygameid_env_var = false;

    // enable owning Steam Applications IDs (mostly builtin apps + dedicated servers)
    bool enable_builtin_preowned_ids = false;

    //subscribed lobby/group ids
    std::set<uint64> subscribed_groups{};
    std::vector<Group_Clans> subscribed_groups_clans{};

    // get the alpha-2 code from: https://www.iban.com/country-codes 
    std::string ip_country = "US";

    // branches info
    //is playing on beta branch + current/forced branch name
    bool is_beta_branch = false;
    long selected_branch_idx{};
    std::vector<Branch_Info> branches{}; // in settings parser we must ensure we have the default "public" branch, force-add it if not defined by the user

    //controller
    struct Controller_Settings controller_settings{};
    std::string glyphs_directory{};

    // allow Steam_User_Stats::FindLeaderboard() to always succeed and create the given unknown leaderboard
    bool disable_leaderboards_create_unknown = false;
    // share leaderboards with other players playing the same game on the same network
    bool share_leaderboards_over_network = false;

    // don't share stats and achievements with the game server
    bool disable_sharing_stats_with_gameserver = false;
    // synchronize user stats/achievements with game servers as soon as possible instead of caching them.
    bool immediate_gameserver_stats = false;

    // steam_game_stats
    std::string steam_game_stats_reports_dir{};

    //overlay
    bool disable_overlay = true;
    bool enable_overlay_bridge = false; // allow ReShade addon bridge even when disable_overlay is true
    bool disable_overlay_activated_callback = false; // suppress GameOverlayActivated_t so the game doesn't pause
    int overlay_hook_delay_sec = 0; // "Saints Row (2022)" needs a lot of time to initialize, otherwise detection will fail
    int overlay_renderer_detector_timeout_sec = 30; // slow-starting games (e.g. A Hat in Time DX9) can take ~17 sec to present the first frame
    bool disable_overlay_achievement_notification = false;
    bool disable_overlay_friend_notification = false;
    bool disable_overlay_achievement_progress = true;
    unsigned overlay_fps_avg_window = 10;
    float overlay_stats_pos_x = 0.0f;
    float overlay_stats_pos_y = 0.0f;
    //warn people who use local save
    bool overlay_warn_local_save = false;
    //disable overlay warning for local save
    bool disable_overlay_warning_local_save = false;
    // should the overlay upload icons to the GPU and display them
    bool overlay_upload_achs_icons_to_gpu = true;
    // sort achievements in the overlay by global percentage (descending) instead of alphabetically
    bool overlay_achievement_sort_by_global_percent = true;
    //disable overlay warning for bad app ID (= 0)
    bool disable_overlay_warning_bad_appid = false;
    // disable all overlay warnings
    bool disable_overlay_warning_any = false;
    Overlay_Appearance overlay_appearance{};
    // toggle overlay buttons
    bool overlay_show_button_user_info = true;
    bool overlay_show_button_achievements = true;
    bool overlay_show_button_test_achievement = true;
    bool overlay_show_button_copy_id = true;
    bool overlay_show_button_screenshots = true;
    bool overlay_show_button_history = true;
    bool overlay_show_button_settings = true;
    bool overlay_show_checkbox_fps = true;
    bool overlay_show_checkbox_frametime = true;
    bool overlay_show_checkbox_playtime = true;
    // whether to auto accept any overlay invites
    bool auto_accept_any_overlay_invites = false;
    // list of user steam IDs to auto-accept invites from
    std::set<uint64_t> auto_accept_overlay_invites_friends{};
    // whether to auto send any overlay invites
    bool auto_send_any_overlay_invites = false;
    // list of user steam IDs to auto-send invites to
    std::set<uint64_t> auto_send_overlay_invites_friends{};
    bool overlay_always_show_user_info = false;
    bool overlay_always_show_fps = false;
    bool overlay_always_show_frametime = false;
    bool overlay_always_show_playtime = false;
    // detailed stats display options
    bool overlay_show_fps_graph = true;
    bool overlay_show_frametime_graph = true;
    bool overlay_show_min_max_avg = true;
    bool overlay_show_percentile_1 = true;
    bool overlay_show_percentile_5 = true;
    bool overlay_show_percentile_01 = false;
    int  overlay_graph_timeframe_sec = 5;  // 1-30 seconds
    // keys used to toggle the overlay, default = Shift + Tab
    std::vector<std::string> overlay_toggle_keys{};
    // 0=disable the F12 screenshot feature
    // default=1
    bool enable_screenshot = true;
    std::vector<std::string> overlay_screenshot_keys{};
    // minimum time interval between achievement notifications (in milliseconds)
    int achievement_notification_delay_ms = 0;

    // free weekend
    bool free_weekend = false;

    // voice chat
    bool enable_voice_chat = false;

    // only use 32 bits for inventory item ids
    bool use_32bit_inventory_item_ids = false;

    // steam hardware flag
    ESteamHardwareType steam_hardware_type = k_ESteamHardwareTypeNone;

    // steam hardware default config
    ESteamHardwareDefaultConfig steam_hardware_def_config = k_ESteamHardwareDefaultConfigNone;

    // steam proton flag
    bool is_under_proton = false;


#ifdef LOBBY_CONNECT
    static constexpr const bool is_lobby_connect = true;
#else
    static constexpr const bool is_lobby_connect = false;
#endif

    Settings(CSteamID steam_id, CGameID game_id, const std::string &name, const std::string &language, bool offline);

    static std::string sanitize(const std::string &name);

    CSteamID get_local_steam_id();
    CGameID get_local_game_id();
    
    CSteamID get_current_steam_id();

    const char *get_local_name();
    void set_local_name(const char *name);

    const char *get_language();
    void set_language(const char *language);

    const char *get_overlay_language();
    void set_overlay_language(const char *language);

    void set_supported_languages(const std::set<std::string> &langs);
    const std::set<std::string>& get_supported_languages_set() const;
    const std::string& get_supported_languages() const;

    void set_game_id(CGameID game_id);

    std::chrono::system_clock::time_point get_purchase_date();
    void set_purchase_date(std::chrono::system_clock::time_point purchase_date);

    void set_lobby(CSteamID lobby_id);
    CSteamID get_lobby();

    bool is_offline();
    void set_offline(bool offline);

    uint16 get_port();
    void set_port(uint16 port);

    //DLC stuff
    void unlockAllDLC(bool value);
    void addDLC(AppId_t appID, std::string name, bool available);
    unsigned int DLCCount() const;
    bool hasDLC(AppId_t appID);
    bool getDLC(unsigned int index, AppId_t &appID, bool &available, std::string &name);

    //installed apps, used by Steam_Apps::BIsAppInstalled()
    void assumeAnyAppInstalled(bool val);
    void addInstalledApp(AppId_t appID);
    bool isAppInstalled(AppId_t appID) const;

    //App Install paths
    void setAppInstallPath(AppId_t appID, const std::string &path);
    bool getAppInstallPath(AppId_t appID, std::string &path);

    //Purchased keys
    void setPurchasedKey(AppId_t appID, const std::string &key);
    bool getPurchasedKey(AppId_t appID, std::string &key) const;

    //mod stuff
    void addMod(PublishedFileId_t id, const std::string &title, const std::string &path);
    void addModDetails(PublishedFileId_t id, const Mod_entry &details);
    Mod_entry getMod(PublishedFileId_t id);
    bool isModInstalled(PublishedFileId_t id);
    std::set<PublishedFileId_t> modSet();

    //leaderboards
    void setLeaderboard(const std::string &leaderboard, enum ELeaderboardSortMethod sort_method, enum ELeaderboardDisplayType display_type);
    const std::map<std::string, Leaderboard_config>& getLeaderboards() const;

    //stats
    const std::map<std::string, Stat_config>& getStats() const;
    std::map<std::string, Stat_config>::const_iterator setStatDefiniton(const std::string &name, const struct Stat_config &stat_config);

    //images
    int add_image(const std::string &data, uint32 width, uint32 height);
    Image_Data* get_image(int handle);

    // overlay auto accept stuff
    void acceptAnyOverlayInvites(bool value);
    void addFriendToOverlayAutoAccept(uint64_t friend_id);
    bool hasOverlayAutoAcceptInviteFromFriend(uint64_t friend_id) const;
    size_t overlayAutoAcceptInvitesCount() const;

    // overlay auto send stuff
    void autoSendAnyOverlayInvites(bool value);
    void addFriendToOverlayAutoSend(uint64_t friend_id);
    bool hasOverlayAutoSendToFriend(uint64_t friend_id) const;
    size_t overlayAutoSendInvitesCount() const;
};

#endif // SETTINGS_INCLUDE_H
