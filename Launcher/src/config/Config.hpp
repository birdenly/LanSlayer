#pragma once
#include <imgui.h>
#include <nlohmann/json.hpp>
#include <string>

struct Config {
    std::string custom_args;
    std::string doom_game_path;
    int renderer =
        0; // 0 = OpenGL (DOOMx64.exe +r_renderAPI 0), 1 = Vulkan (DOOMx64vk.exe +r_renderAPI 1)
    bool xp_multiplier_enabled = false;
    float xp_multiplier = 1.0f;
    bool unlock_all_enabled = false;
    bool snapmap_enabled = false;
    bool coop_campaign_enabled = false;
    std::string coop_campaign_map = "game/sp/resource_ops/resource_ops";
    bool skip_intro_enabled = true;

    int net_peerTimeoutInSeconds = 120;
    int net_peerTimeoutInSeconds_Lobby = 120;
    int net_connectTimeoutInSeconds = 120;
    int net_waitOnPeerToLoadTimer_Seconds = 120;
    int net_forceStartMatchTimeLimit = 120;
    int net_peerTimeoutDuringLoadMS = 120000;

    ImVec4 baseColor = ImVec4(0.1333f, 0.6627f, 0.2824f, 1.0f); // #22a948
    ImVec4 baseHover = ImVec4(0.1059f, 0.5608f, 0.2353f, 1.0f);
    ImVec4 baseActive = ImVec4(0.0863f, 0.4784f, 0.1961f, 1.0f);
};

Config load_config(const std::string& file);
void save_config(const Config& cfg, const std::string& file);
