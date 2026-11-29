# Launch args
### Rendering API
`+r_renderAPI 0` OpenGL

`+r_renderAPI 1` Vulkan

`+com_skipIntroVideo 1` Skips intro videos

`+net_dedicatedServerGate_Enable 0` Disables the online check that queries Bethesda's dedicated server gatekeeper before unlocking Multiplayer/Private Match menus.

`+net_peerTimeoutDisabled 1` Completely disables CheckHeartBeats and IsLosingConnectionToHost timeout kicks, preventing players from dropping when disk I/O pauses heartbeats.

`+net_peerTimeoutDuringLoadMS 120000` Time (in ms; 120000 = 2 minutes) the host waits for a peer during map load before giving up and entering the match without them.

`+net_peerTimeoutInSeconds 120` Time (in seconds) without a response before a connected peer is disconnected in-game.

`+net_peerTimeoutInSeconds_Lobby 120` Time (in seconds) without a response before a peer is disconnected while in the lobby.

`+net_connectTimeoutInSeconds 120` Maximum time (in seconds) allowed to establish an initial connection to a lobby/host.

`+net_waitOnPeerToLoadTimer_Seconds 120` After a client finishes joining/loading, how long (in seconds) to wait for remaining clients before forcing the match to start.

`+net_waitOnPeersToLoadMinimumCount 2` Minimum number of clients required before the host is allowed to force everyone into the match if other peers are still loading.

`+net_forceStartMatchTimeLimit 120` Maximum time (in seconds) before allowing a forced match start.

`+com_logFile 2` / `+logFile 2` Logs console output to `%USERPROFILE%\Saved Games\id Software\DOOM\base\qconsole.log` (use `+logFile 2` to ensure full console output is flushed immediately).

`+logFileName <filename>` Overrides the default `qconsole.log` filename (useful when running multiple instances simultaneously).

0: Disabled

1: Writes logs to disk periodically or when the game closes.

2: Writes each line immediately, ideal for diagnosing freezes and crashes.

### Windowed & Display
`+r_fullscreen 0` Runs the game in windowed mode (Note: DOOM 2016 does not recognize `+seta` on the command line; pass CVars directly with `+`).

`+r_mode -1` Enables custom window dimensions (`+r_windowWidth` / `+r_windowHeight`).

`+r_windowWidth <width>` Sets window width when `+r_mode -1` is active.

`+r_windowHeight <height>` Sets window height when `+r_mode -1` is active.

### Networking, Lobbies & Diagnostics
`+connect_lobby <steam_lobby_id>` Connects directly to a specific 64-bit Steam Lobby ID on startup.

`+gl_verifyMapSpawnCount 0` Disables the `Local Map Spawn Count didn't match remote Map Spawn Count` mismatch check (required for Co-op Campaign where the Host spawns server-only SP entities such as `GameChallenge` and `AIDirector`).

`+net_outputLogInfo 2` Increases network/session diagnostic logging verbosity.

`+net_debugSteamLobby 1` Logs detailed Steam Lobby backend events.

`+net_debugBaseStates 1` Logs session state machine transitions.

`+lobby_autoReady 1` Automatically marks the local player as ready in the lobby.

`+lobby_emulatePrivateAsPublic 1` Emulates private lobbies as public for local/LAN discovery.

`+lobby_enableInitialTeamAssignment 0` Disables automatic team rebalancing on match start.

`+lobby_localUserInitialTeam <team>` Sets the initial team index for the local user (e.g., `4`).

`+lobby_IntermissionSecMin <sec>` / `+lobby_IntermissionSecMax <sec>` Sets lobby intermission timer bounds in seconds.

`+lobby_FinalCountdownSec <sec>` Sets lobby final countdown duration in seconds.

`+lobby_MinPlayersToStartCountdown <n>` / `+lobby_MinPlayersToStartGame <n>` Sets minimum player counts required to start countdown and match.

`+menu_allowPrivateMatch 1` Forces the Private Match option to remain enabled in the menu.

`+menu_startMatchAlwaysAllowed 1` Allows the host to start a match from the lobby regardless of normal readiness/player restrictions.

`+gc_minPlayersInPrivateMatch 1` Lowers the minimum required players to 1 so Private Matches don't immediately end or refuse to start when playing solo or with fewer than 2 players.

`+metrics_allowStatsAndXPInPrivateMatch 1` Enables earning stats, medals, and XP in Private Matches.

`+hud_showXPGainsInPrivateMatch 1` Displays +XP popups on the HUD during Private Matches.

`+metrics_xpMultiplier 0` Scalar multiplier applied to earned XP

### SnapMap
`+com_gameMode 1`

`+com_gameType 1`

### DevMode
`+devMode_enable 1`

`+devMode_skipCorruptedSaves 1`
