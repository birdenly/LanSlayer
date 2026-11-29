# Co-op Campaign (WIP) — Testing & Handoff Guide

This branch (`campaign-coop`) contains experimental work to run **DOOM (2016) Single-Player Campaign maps in 2-player online/LAN Co-op** without converting the session into SnapMap or Multiplayer.

---

## 1. Current Status

- **Working:**
  - Host (`Player1`) boots an SP map (`game/sp/resource_ops/resource_ops`, etc.) into an online/public Steam `LOBBY_TYPE_GAME` (`gameType = 0`, `matchFlags = 0x22`).
  - Peer (`Player2`) joins via `+connect_lobby <steam_lobby_id>` directly into the SP lobby (`sess_state = 5`, `LOBBY_TYPE_GAME`).
  - Triggering `StartMatch` on Host (`[session + 0x2ea2a] = 1` in `State 4`) transitions both Host and Peer through `sess_state = 19` (`STATE_LOADING`) into `sess_state = 20` (`STATE_INGAME`), bypassing the SP `"Press SPACE to Continue"` load-screen wait and Peer `GetGameChallenge()` NULL errors.
  - **Player 2 (Peer)** spawns, sees the 3D world, and can walk around.
- **Known Blocker (Incomplete):**
  - **Player 1 (Host)** gets stuck on a **black screen / in-game menu** (`menu_shell_ingame`) and cannot enter gameplay.
  - Host log (`host_coop.log`) shows:
    - `idMenuShellLocal::InitializeManager: GAME`
    - `Everyone joined - starting 1 people in-game`
    - `idLoadScreen::LevelLoadCompleted()`
    - `SAVEGAME` (`AUTOSAVE0`)
    - Repeating: `Player spawn failed! / Spawn command (0) failed. / SPAWN: Spawn result FAILED - NULL player. data.player: player2 (Player2)`
    - Unlike Peer (`peer_coop.log`), Host does **not** run `Menumanager_Shell Activate` after `LevelLoadCompleted()`.

---

## 2. Launcher Option (`Co-op Campaign (WIP)`)

In `LanSlayer_Launcher.exe` -> **Launcher** tab:
1. Check **`Co-op Campaign (WIP)`** (mutually exclusive with `SnapMap`).
2. Set **Co-op Map** (default: `game/sp/resource_ops/resource_ops`).
3. What the launcher passes automatically:
   - `+lobby_autoReady 1 +lobby_emulatePrivateAsPublic 1 +lobby_enableInitialTeamAssignment 0 +lobby_localUserInitialTeam 4 +gl_verifyMapSpawnCount 0`
   - `+map <Co-op Map>` (only added if `+connect_lobby` is **not** present in **Custom Arguments**, so Peer can use the same checkbox and pass `+connect_lobby <lobby_id>` in Custom Arguments).

> **Important:** The default `.xdelta` patches in `Launcher/patches/DOOM/xdelta/` are still the standard MP/SnapMap LAN patches. To test Co-op Campaign, the `DOOMx64.exe` (OpenGL) binary also needs the Co-op Campaign patches listed below (applied to a separate copy/hardlink such as `DOOM_LAN/DOOMx64_coop.exe` so the original `DOOMx64.exe` stays clean).

---

## 3. Binary Patches (`DOOMx64.exe` OpenGL, `VA = offset + 0x140000a00`)

| # | Name | File Offset | Original Bytes | Patched Bytes | Purpose |
|---|---|---|---|---|---|
| 1 | `Common_Map_f` online flags 1 | `0x158b1f8` | `bb28000000` | `bb22000000` | Set `matchFlags = 0x22` (online) |
| 2 | `Common_Map_f` online flags 2 | `0x158b1fd` | `b82a000000` | `b822000000` | Set `matchFlags = 0x22` (online) |
| 3 | `idLobby::StartHosting` SP online | `0x180eced` | `7615` | `eb15` | Keep `MATCH_FLAG_ONLINE` for SP |
| 4 | `idSteamLobby::CreateGameLobby` Public | `0x1ad2800` | `ba03000000` | `ba02000000` | Create Public Steam lobby (`2`) |
| 5 | `Common_Map_f` skip `StartMatch` | `0x158b44c` | `ff9070020000` | `909090909090` | Stay in lobby (`sess_state = 4`) for Peer |
| 6 | `Common_Map_f` skip `Wait5` | `0x158b461` | `e84a2b0000` | `9090909090` | Skip 5s wait in `Common_Map_f` |
| 7 | `HandlePendingInvite` allow SP | `0xf9d782` | `0f85f2000000` | `909090909090` | Allow `gameType == 0` on `+connect_lobby` |
| 8 | `HandlePendingInvite` skip Hydra | `0xf9d78f` | `747c` | `eb7c` | Skip Hydra `SLCheckUser` check |
| 9 | `HandlePendingInvite` connect direct | `0xf9d80d` | `488bcbe84bbaffff488b0d14526902488b01ff9088` | `488b0d84bc7003488b01ff9000060000e928ffffff` | Call `session->ConnectToPendingInvite()` |
| 10 | `State_Transition_Game_Lobby` mapName | `0xf998e5` | `83bb64010000017411` | `83bb64010000027522` | Preserve SP `mapName` (`gameType != 2`) |
| 11 | `State_Transition_Game_Lobby` gameMode | `0xfaa31e` | `83b864010000014c8b010f95c2ffc241ff90c0010000` | `8b806401000085c0740c4c8b0189c241ff90c0010000` | Skip `SetGameMode(2)` when `gameType == 0` |
| 12 | Skip SP `"Press SPACE to Continue"` | `0x169c6d0` | `40382d61a0fb01` | `e9bf0100009090` | Auto-proceed to `FinalizeMapChange` |
| 13 | `RunFrame` NULL `GameChallenge` | `0x3adbf8` | `0f849b020000` | `0f8480020000` | Guard NULL `GameChallenge` on Peer |
| 14 | `GetGameChallenge` return NULL | `0x38f14f` | `7437` | `742d` | Return `NULL` instead of `FatalError` |
| 15 | `0x140975b49` NULL check | `0x975149` | `83b83835000000741a` | `e93aa0a1ff90909090` | Jump to cave at `0x14038fb88` |
| 16 | `0x14038fb88` NULL check cave | `0x38f188` | `488d0dd1dfca01e8ac31efffcccccccccccccccccccccccc` | `4885c0740d83b838350000000f85b85f5e00e9cd5f5e00cc` | Safe NULL check for `GameChallenge` |
| 17 | `State 4` `StartMatch` trigger | `0x198981e` | `e8ddb8c0ff0fb69090010000d0eaf6d2f6c2010f8591000000488b8bd80503004885c90f8481` | `80bb2aea0200000f849d000000c6832aea0200004531c031d24889d9e85121c1ffe984000000` | Write `1` to `[session + 0x2ea2a]` to trigger `StartMatch(session, 0, 0)` |

---

## 4. How to Test (Step-by-Step)

### Option A: Two Instances on One PC (Local Loopback / Goldberg)
1. Prepare two instance folders (e.g., `DOOM_LAN/Instance0` and `DOOM_LAN/Instance1`) with junctions to `base`, `virtualtextures`, `EmptySteamDepot`, `patches`, hardlinks for `bink2w64.dll` / `superscriptx64.dll` / `CChromaEditorLibrary.dll`, the patched `DOOMx64_coop.exe` hardlinked as `DOOMx64.exe`, and `steam_settings/configs.user.ini` with distinct `account_name` (`Player1` / `Player2`) and `account_steamid` (`76561198000000001` / `76561198000000002`).
2. **Launch Host (`Instance0`)** using `LanSlayer_Launcher.exe` (pointed at `Instance0`, **`Co-op Campaign (WIP)`** checked, Renderer = **OpenGL**, plus optional `+logFile 2 +logFileName host_coop.log` in Custom Arguments).
3. Wait until Host reaches the SP lobby (`sess_state == 4`, `lobby_id != 0` at `[[base + 0x46a9e98] + 0xfaf0 + 0x8] + 0x17d8`).
4. Close the `\Sessions\*\BaseNamedObjects\Zion` mutant handle in Host (`Instance0`) so a second `DOOMx64.exe` can start.
5. **Launch Peer (`Instance1`)** with **`Co-op Campaign (WIP)`** checked and `+connect_lobby <lobby_id> +logFile 2 +logFileName peer_coop.log` in Custom Arguments.
6. Wait until Peer reaches `sess_state == 5` (`LOBBY_TYPE_GAME`).
7. Write `1` to `[session + 0x2ea2a]` on Host (`Instance0`) to trigger `StartMatch`.
8. Both instances load the map (`sess_state == 19` -> `20`). Check logs in `%USERPROFILE%\Saved Games\id Software\DOOM\base\host_coop.log` and `peer_coop.log`.

### Option B: Two PCs
1. Apply the 17 patches to `DOOMx64.exe` on both PCs (keeping a `.bak` backup).
2. On **PC 1 (Host)**: open `LanSlayer_Launcher.exe`, select **OpenGL**, check **`Co-op Campaign (WIP)`**, optionally add `+logFile 2 +logFileName host_coop.log`, and click **Launch Game**.
3. On **PC 2 (Peer)**: obtain the Steam Lobby ID (via Goldberg Lobby Connect or session memory) and launch with **`Co-op Campaign (WIP)`** checked + `+connect_lobby <lobby_id>` in **Custom Arguments**.
4. Trigger `StartMatch` on Host (`[session + 0x2ea2a] = 1`, or via a future UI button / hotkey).

---

## 5. Next Debugging Leads for Continuation
1. **Why P1 (Host) is stuck on black screen / in-game menu:**
   - Compare `FinalizeMapChange` (`0x141587f40`) and `Common_Map_f` (`0x14158b690`) between Host and Peer.
   - Check why `host_coop.log` does not print `Menumanager_Shell Activate` after `LevelLoadCompleted()` while `peer_coop.log` does.
   - Inspect `idMenuShellLocal` (`0x1444e8de0`, manager at `+0x18`, SWF at `+0x20`, active byte at `swf + 0x1b4`) on Host vs Peer in `sess_state == 20`.
2. **Why Host logs `SPAWN: Spawn result FAILED - NULL player. data.player: player2 (Player2)`:**
   - Inspect `0x140856de9` / `0x140857190` and `0x140e8d0c0` to see why `player2` resolves to `NULL` on Host during spawn commands.
