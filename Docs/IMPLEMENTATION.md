## How It Works

### 1. Title Storage Loop
On startup and when entering Multiplayer, the game calls `idSessionLocal::UpdateTitleStorage` to download configuration data (`tss.bin`) from Bethesda servers. When offline, this request never completes and leaves the game stuck on `NOTICE: Loading title storage.`

The executable is patched to take the built-in disabled routine in `UpdateTitleStorage` and force `IsTitleStorageReady()` to return `true`, skipping the loading screen on the first frame.

### 2. Dedicated Server Gatekeeper & Endpoint Checks
Selecting **Private Match** queries Bethesda's gatekeeper server (`198.20.198.48/gatekeeper`) and pings dedicated server endpoints. When unreachable, the game blocks access with `Unable to reach dedicated server endpoints.`

Both `IsDedicatedServerGatePassed` and the endpoint ping check are patched to return `true` immediately, unlocking the Private Match menu without any network dependency.

### 3. Private Match Local Hosting
Starting a Private Match originally required a cloud dedicated server (`State_Find_Dedicated_Instance`). If none was available, it failed with `Unable to find a dedicated server.` It also prevented starting a match with fewer than 2 players.

The lobby and session start routines (`CanStartPrivateMatch`, `StartMatch`, and minimum players) were patched to bypass dedicated server allocation and host locally as a listen server over P2P.

### 4. LAN Join & P2P Connection Fix
When a second player joins a Private Match lobby over LAN, the `OnP2PSessionRequest` callback called `SteamFriends()->GetFriendPersonaName()` before accepting the session. On LAN where players are not on an online Steam friends list, this caused an access violation crash (`0xC0000005`) on the host.

The redundant persona name lookup was removed so `AcceptP2PSessionWithUser` executes immediately, allowing players to join lobbies seamlessly.

### 5. Local XP, Leveling & Progression
By default, Private Matches disabled all XP and stat gains (`metrics_allowStatsAndXPInPrivateMatch = 0`), hid HUD XP popups (`hud_showXPGainsInPrivateMatch = 0`), cleared the post-match summary (`idGameLocal::UpdateMatchResults`), and kept the Title Storage variable `giveXP` locked to `0`.

These checks were patched in the executable so kills, medals, challenges, post-match XP summaries, in-game taunts (`allowTaunts`), and level-ups work in Private Matches and save directly to your local profile (`profile.bin`). You can customize `+metrics_xpMultiplier`

### 6. SnapMap LAN Co-op
Retail SnapMap was designed around Bethesda Hydra cloud servers for account authentication, hub menus, and map validation. Without internet connection, entering SnapMap would hang on `NOTICE: Signing into DOOM Services` (Dialog `0x97`), lock menu tabs, and prevent starting multiplayer lobbies.

The executable is patched to bypass online account and privilege checks, unlock all SnapMap tabs, disable HMAC signature validation (`CYBERDEMON`) to allow playing maps from any source, and redirect matchmaking into a local P2P listen server lobby. Network timeouts (`CheckHeartbeats`, `MapFinishedLoading`, `net_peerTimeoutDuringLoadMS`) and packet congestion drops were also patched to ensure players stay connected and load together smoothly over LAN.

### 7. Co-op Campaign (Singleplayer Maps over LAN)
Singleplayer campaign maps (`game/sp/*`) reside in `gameresources.resources` (default `com_gameMode 0`), whereas SnapMap (`com_gameMode 1`, `snap_gameresources.resources`) does not contain `game/sp/*` maps. Loading SP maps with `gameType = 1` (COOP) fails on missing SnapMap-only decls (`mp/modes/coop/game_challenge`, `ai/conductor/coop/snapmap_default`), and `gameType = 2` (PVP) crashes on AI entity spawning. Keeping `gameType = 0` (SP) loads SP maps cleanly, requiring only lobby/session gate patches in `DOOMx64.exe` (OpenGL):

1. **Online Lobby Creation (`Common_Map_f`, `idLobby::StartHosting`, `idSteamLobby::CreateGameLobby`):**
   - `0x158b1f8` & `0x158b1fd`: Set `MATCH_FLAG_ONLINE` (`0x02`) and clear `MATCH_FLAG_OFFLINE` (`0x08`) when launching an SP map via `+map game/sp/...`.
   - `0x180eced` (`76 15` → `eb 15`): Prevent `idLobby::StartHosting` from stripping `MATCH_FLAG_ONLINE` when `gameType == 0`.
   - `0x1ad2800` (`ba 03 00 00 00` → `ba 02 00 00 00`): Create the Steam lobby as `k_ELobbyTypePublic` (`2`) instead of `k_ELobbyTypeInvisible` (`3`).
   - `0x158b44c` & `0x158b461`: NOP `StartMatch` and `Wait5` in `Common_Map_f` so the Host remains in `STATE_GAME_LOBBY_HOST` (`sess_state = 4`) for peers to join.
2. **Peer Invite / `+connect_lobby` Acceptance (`idMenuManager_Shell::HandlePendingInvite`):**
   - `0xf9d782` (`0f 85 f2 00 00 00` → `90*6`): Allow `gameType == 0` instead of failing with `ERROR: Unsupported game type for network game play invites`.
   - `0xf9d78f` (`74 7c` → `eb 7c`) & `0xf9d80d`: Bypass Hydra `SLCheckUser` and invoke `session->ConnectToPendingInvite()` (`vtable+0x600`) directly.
3. **Preserve SP Map & Defaults in Lobby (`State_Transition_Game_Lobby`):**
   - `0xf998e5` (`83 bb 64 01 00 00 01 74 11` → `83 bb 64 01 00 00 02 75 22`): Only run the MP playlist/map fixup (`mp_templar`) when `gameType == 2`, preserving `game/sp/*`.
   - `0xfaa31e`: Skip `common->SetGameMode(2)` (`Setting up multi-player defaults...`) when `gameType == 0`.
4. **Load Completion & Peer `GameChallenge` Guard:**
   - `0x169c6d0` (`40 38 2d 61 a0 fb 01` → `e9 bf 01 00 00 90 90`): Skip the SP "Press Space to Continue" load-screen wait loop so Host and Peer transition together into `STATE_INGAME` (`sess_state = 20`).
   - `0x3adbf8`, `0x38f14f`, `0x975149`, `0x38f188`: Make `GetGameChallenge()` return `NULL` safely instead of raising `ERROR: Game Challenge entity is not set` on the Peer before the Host's first snapshot replicates `sp/mode/sp_campaign_game_challenge`, and pass `+gl_verifyMapSpawnCount 0`.
