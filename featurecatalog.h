#ifndef FEATURECATALOG_H
#define FEATURECATALOG_H

#include <QString>
#include <QVector>
#include <utility>

// A "misc" option that belongs to a parent feature (e.g. "Tint Color" belongs to "Noclip").
// Can itself hold nested options (e.g. "Rainbow" -> "Speed"/"Saturation"/"Value"),
// which is what lets the UI draw a sub-arrow on an option that has its own misc panel.
struct FeatureOption {
    QString name;
    QString description;
    QVector<FeatureOption> options;

    FeatureOption(QString n, QString d = QString(), QVector<FeatureOption> o = {})
        : name(std::move(n)), description(std::move(d)), options(std::move(o)) {}
};

struct FeatureInfo {
    QString tab;
    QString name;
    QString description;
    QString sourceCategory;
    QString sourceFile;
    QVector<FeatureOption> options; // misc options shown behind the expand arrow; empty = no arrow

    FeatureInfo(QString t, QString n, QString d, QString sc, QString sf, QVector<FeatureOption> o = {})
        : tab(std::move(t)), name(std::move(n)), description(std::move(d)),
          sourceCategory(std::move(sc)), sourceFile(std::move(sf)), options(std::move(o)) {}
};

inline QVector<FeatureInfo> featureCatalog()
{
    QVector<FeatureInfo> items;

    // ---- Macros (Bot.cpp) ----
    items.append(FeatureInfo("Macros", "Record Inputs", "Records player inputs into a replay file.", "Bot", "Bot.cpp"));
    items.append(FeatureInfo("Macros", "Save Replay", "Saves the current replay to the selected replay file.", "Bot", "Bot.cpp"));
    items.append(FeatureInfo("Macros", "Load Replay", "Loads the selected replay file.", "Bot", "Bot.cpp"));
    items.append(FeatureInfo("Macros", "Delete Replay", "Deletes the selected replay file.", "Bot", "Bot.cpp"));

    // ---- Bypass ----
    items.append(FeatureInfo("Bypass", "Allow Low Volume", "Allows setting the volume lower than 3%.", "Bypass", "AllowLowVolume.cpp"));
    items.append(FeatureInfo("Bypass", "Character Filter Bypass", "Allows you to bypass the character filter on any text field.", "Bypass", "CharacterFilter.cpp"));
    items.append(FeatureInfo("Bypass", "Character Limit Bypass", "Allows you to bypass the character limit of any text field.", "Bypass", "CharacterLimit.cpp"));
    items.append(FeatureInfo("Bypass", "Checkpoint Limit", "Allows you to place more than 50 checkpoints in practice mode.", "Bypass", "CheckpointLimit.cpp"));
    items.append(FeatureInfo("Bypass", "Comment History Bypass", "Allows you to see any user's comment history. (Created by Uproxide)", "Bypass", "CommentHistory.cpp"));
    items.append(FeatureInfo("Bypass", "Instant Complete", "The source file registers this option but does not provide a dedicated description.", "Bypass", "InstantComplete.cpp"));
    items.append(FeatureInfo("Bypass", "Menu Gameplay", "The source file registers this option but does not provide a dedicated description.", "Bypass", "MenuGameplay.cpp"));
    // Practice Music Sync / Music Customizer are two independent toggles in the same file, not parent+misc
    items.append(FeatureInfo("Bypass", "Practice Music Sync", "Control registered by the source project; its individual description is not specified.", "Bypass", "MusicUnlocker.cpp"));
    items.append(FeatureInfo("Bypass", "Music Customizer", "Control registered by the source project; its individual description is not specified.", "Bypass", "MusicUnlocker.cpp"));
    items.append(FeatureInfo("Bypass", "Pause Buffering", "Prevents the game from blocking pause buffering.", "Bypass", "PauseBuffering.cpp"));
    items.append(FeatureInfo("Bypass", "Unlock Icons", "The source file registers this option but does not provide a dedicated description.", "Bypass", "UnlockIcons.cpp"));
    items.append(FeatureInfo("Bypass", "Unlock Main Levels", "Unlocks any locked main levels.", "Bypass", "UnlockMainLevels.cpp"));
    items.append(FeatureInfo("Bypass", "Unlock Shops", "Unlock all shops in the game", "Bypass", "UnlockShops.cpp"));
    items.append(FeatureInfo("Bypass", "Unlock Vaults", "Unlock all vaults and secrets in the game.", "Bypass", "UnlockVaults.cpp"));

    // ---- Creator ----
    items.append(FeatureInfo("Creator", "Level Copy Bypass", "Allows you to copy any level.", "Creator", "CopyHack.cpp"));
    items.append(FeatureInfo("Creator", "Custom Object Bypass", "Allows you to go beyond the 1000 object limit for custom objects.", "Creator", "CustomObjectBypass.cpp"));
    items.append(FeatureInfo("Creator", "Default Song Bypass", "Unlocks hidden songs in the level editor", "Creator", "DefaultSongBypass.cpp"));
    items.append(FeatureInfo("Creator", "Editor Wave Trail", "Enables the wave trail in the Editor", "Creator", "EditorWaveTrail.cpp"));
    items.append(FeatureInfo("Creator", "Free Scroll", "Removes camera constraints in the level editor", "Creator", "FreeScroll.cpp"));
    items.append(FeatureInfo("Creator", "Hide Triggers", "Hides all triggers while playtesting the level in editor.", "Creator", "HideTriggers.cpp"));
    items.append(FeatureInfo("Creator", "Hide UI", "Hides the UI in the editor.", "Creator", "HideUI.cpp"));
    items.append(FeatureInfo("Creator", "Level Edit", "Allows you to access the level editor from the pause menu in any level.", "Creator", "LevelEdit.cpp"));
    items.append(FeatureInfo("Creator", "No (C) Mark", "Removes the copy mark from your levels when uploading.", "Creator", "NoCopyMark.cpp"));
    items.append(FeatureInfo("Creator", "Reset Percent on Save", "Resets a level's percent to 0% when saved/unverified.", "Creator", "ResetPercentOnSave.cpp"));
    items.append(FeatureInfo("Creator", "Slider Limit", "Removes the min/max limit on sliders.", "Creator", "SliderLimit.cpp"));
    items.append(FeatureInfo("Creator", "Smooth Editor Trail", "Makes the trail in editor playback smoother.", "Creator", "SmoothTrail.cpp"));
    items.append(FeatureInfo("Creator", "Verify Bypass", "Automatically verifies levels for you.", "Creator", "VerifyHack.cpp"));

    // ---- Global ----
    items.append(FeatureInfo("Global", "Audio Speed", "Changes the playback speed of the level's audio.", "Global", "AudioSpeed.cpp", {
        FeatureOption("Speed", "The speed multiplier applied to the audio."),
        FeatureOption("Sync with Speedhack", "Sync audio speed with speedhack, if it's enabled.")
    }));
    items.append(FeatureInfo("Global", "Click Between Frames", "Toggle the Click Between Frames mod.", "Global", "CBFToggle.cpp"));
    // Compact Editor Levels / Compact Profile Comments are two independent toggles, not parent+misc
    items.append(FeatureInfo("Global", "Compact Editor Levels", "Enables the compact view when browsing custom editor levels. (Adapted from code by Cvolton, created by RayDeeUx)", "Global", "CompactViews.cpp"));
    items.append(FeatureInfo("Global", "Compact Profile Comments", "Control registered by the source project; its individual description is not specified.", "Global", "CompactViews.cpp"));
    items.append(FeatureInfo("Global", "Discord RPC", "Display your current status in Discord.", "Global", "DiscordRPC.cpp", {
        FeatureOption("Update interval (ms)", "How often the RPC should update. Lower values may cause lag."),
        FeatureOption("Time mode", "Defines how the time is displayed in the RPC."),
        FeatureOption("Menus", "Script fields used for the main menu presence."),
        FeatureOption("Editor", "Script fields used for the level editor presence."),
        FeatureOption("Levels", "Script fields used while playing a level."),
        FeatureOption("Platformer", "Script fields used while playing a platformer level."),
        FeatureOption("Buttons", "Configures the two optional profile buttons shown in the RPC."),
        FeatureOption("Button 1", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Button 2", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Global", "FPS Bypass", "The source file registers this option but does not provide a dedicated description.", "Global", "FPSBypass.cpp"));
    items.append(FeatureInfo("Global", "Lock Cursor", "The source file registers this option but does not provide a dedicated description.", "Global", "LockCursor.cpp"));
    items.append(FeatureInfo("Global", "No Short Numbers", "Removes any number abbreviations. (Example: 23.4K -> 23400)", "Global", "NoShortNumbers.cpp", {
        FeatureOption("Thousands Separator", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Global", "Pitch Shift", "The source file registers this option but does not provide a dedicated description.", "Global", "PitchShift.cpp"));
    // Auto Safe Mode is a standalone toggle; Safe Mode is its own toggle with its own misc
    items.append(FeatureInfo("Global", "Auto Safe Mode", "Automatically enables safe mode if cheats are enabled", "Global", "SafeMode.cpp"));
    items.append(FeatureInfo("Global", "Safe Mode", "Control registered by the source project; its individual description is not specified.", "Global", "SafeMode.cpp", {
        FeatureOption("Freeze Attempt Count", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Freeze Jump Count", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Global", "Speedhack", "The source file registers this option but does not provide a dedicated description.", "Global", "Speedhack.cpp"));
    items.append(FeatureInfo("Global", "Physics Bypass", "The source file registers this option but does not provide a dedicated description.", "Global", "TPSBypass.cpp"));
    items.append(FeatureInfo("Global", "Transition Speed", "The source file registers this option but does not provide a dedicated description.", "Global", "TransitionSpeed.cpp"));
    items.append(FeatureInfo("Global", "Transparent Lists", "Makes list backgrounds transparent.", "Global", "TransparentLists.cpp"));

    // ---- Labels (shown under the "Visual" tab) ----
    items.append(FeatureInfo("Visual", "Show Labels", "Toggles the visibility of the labels.", "Labels", "Labels.cpp"));
    items.append(FeatureInfo("Visual", "Cheat Indicator", "Shows a red indicator if you have any cheats enabled.", "Labels", "Labels.cpp", {
        FeatureOption("Show on Endscreen", "Shows the cheat indicator on the level end screen."),
        FeatureOption("Show only Cheating", "Hides the cheat indicator if you're not cheating."),
        FeatureOption("Scale", "The scale of the cheat indicator."),
        FeatureOption("Opacity", "The opacity of the cheat indicator."),
        FeatureOption("Alignment", "The alignment of the cheat indicator.")
    }));
    items.append(FeatureInfo("Visual", "Add New", "Adds a new custom label.", "Labels", "Labels.cpp"));

    // ---- Level ----
    items.append(FeatureInfo("Level", "Accurate Percentage", "Allows for more decimals in a level percentage, and adds other useful utilities.", "Level", "AccuratePercentage.cpp", {
        FeatureOption("Normal Mode", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Decimal Places", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Fix 0% bug", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Formatted Timer", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Visual", "Always Show Coins", "Always shows the uncollected variant of the coins.", "Level", "AlwaysShowCoins.cpp"));
    items.append(FeatureInfo("Level", "Auto LDM", "Automatically enables LDM upon entering a level", "Level", "AutoLDM.cpp"));
    items.append(FeatureInfo("Level", "Auto Pickup Coins", "Automatically picks up coins", "Level", "AutoPickupCoins.cpp"));
    items.append(FeatureInfo("Level", "Auto Practice Mode", "Automatically enables practice mode when entering a level. (Created by Uproxide)", "Level", "AutoPracticeMode.cpp"));
    items.append(FeatureInfo("Level", "Auto Song Download", "Auto-download song and SFX files when viewing an online level. (Created by Uproxide)", "Level", "AutoSongDownload.cpp"));
    items.append(FeatureInfo("Level", "Force Platformer", "Forces platformer mode when playing a level", "Level", "ForcePlatformer.cpp"));
    items.append(FeatureInfo("Level", "Freeze Attempts", "The source file registers this option but does not provide a dedicated description.", "Level", "FreezeAttempts.cpp"));
    items.append(FeatureInfo("Visual", "Hide Level Complete VFX", "Hides the explosion, fireworks, and particles seen when completing a level. (Created by RayDeeUx)", "Level", "HideLevelCompleteVFX.cpp"));
    items.append(FeatureInfo("Visual", "Hide Pause Menu", "Hides the pause menu. Useful for taking screenshots of levels.", "Level", "HidePauseMenu.cpp"));
    items.append(FeatureInfo("Level", "Hitbox Multiplier", "Control registered by the source project; its individual description is not specified.", "Level", "HitboxMultiplier.cpp", {
        FeatureOption("Player Multiplier", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Solid Multiplier", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Hazard Multiplier", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Level", "Instant Mirror", "Removes the mirror portal transition.", "Level", "InstantMirror.cpp"));
    items.append(FeatureInfo("Level", "Legacy Reverse Physics", "Forces old upside down physics among other old physics changes.", "Level", "LegacyReversePhysics.cpp"));
    items.append(FeatureInfo("Visual", "Match Percent/Time Fonts", "Matches the level percentage/level time UI element's font with the font used in a level. (Created by RayDeeUx)", "Level", "MatchLabelFonts.cpp"));
    items.append(FeatureInfo("Visual", "Mute Level SFX", "Disables SFX/Edit SFX triggers. (Created by RayDeeUx)", "Level", "MuteLevelSFX.cpp"));
    items.append(FeatureInfo("Visual", "No Object Glow", "Disables all glow coming from objects", "Level", "NoGlow.cpp"));
    items.append(FeatureInfo("Visual", "No Mirror", "The source file registers this option but does not provide a dedicated description.", "Level", "NoMirror.cpp"));
    items.append(FeatureInfo("Visual", "No Particles", "Hides portal, coin, custom, etc particles in levels.", "Level", "NoParticles.cpp", {
        FeatureOption("No Misc. Particles", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("No Custom Particles", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Visual", "No Portal Lightning", "Disables lightning effects when passing through size change portals and more.", "Level", "NoPortalLightning.cpp"));
    items.append(FeatureInfo("Visual", "No Shaders", "Disables shaders.", "Level", "NoShader.cpp"));
    items.append(FeatureInfo("Level", "Pause Countdown", "Control registered by the source project; its individual description is not specified.", "Level", "PauseCountdown.cpp", {
        FeatureOption("Countdown Time", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Level", "Pause During Complete", "Allows you to pause during the level complete cutscene.", "Level", "PauseDuringComplete.cpp"));
    items.append(FeatureInfo("Level", "All Modes in Platformer", "The source file registers this option but does not provide a dedicated description.", "Level", "PlatGamemodes.cpp"));
    items.append(FeatureInfo("Level", "Practice Coins", "Allows you to collect coins in practice mode.", "Level", "PracticeCoins.cpp"));
    items.append(FeatureInfo("Level", "Practice Fix", "Properly saves and restores the player's data when respawning from a checkpoint.", "Level", "PracticeFix.cpp"));
    items.append(FeatureInfo("Level", "Random Seed", "Sets a seed of choice for all random triggers.", "Level", "RandomSeed.cpp", {
        FeatureOption("Seed", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Visual", "Show Hitboxes", "Control registered by the source project; its individual description is not specified.", "Level", "ShowHitboxes.cpp", {
        FeatureOption("Show In Editor", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Hide Player", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Hitboxes On Death", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Custom Colors", "Control registered by the source project; its individual description is not specified.", {
            FeatureOption("Solid Color", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Danger Color", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Other Color", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Player Color", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Player Color Inner", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Player Color Rotated", "Control registered by the source project; its individual description is not specified.")
        }),
        FeatureOption("Border Size", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Fill Alpha", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Trail Length", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Level", "Show Triggers", "Renders triggers during gameplay", "Level", "ShowTriggers.cpp"));
    items.append(FeatureInfo("Level", "Smart StartPos", "Makes the start positions automatically pick the correct gamemode and speed. (This only works in levels without directional changes.)", "Level", "SmartStartPos.cpp"));
    items.append(FeatureInfo("Level", "StartPos Switcher", "Allows you to switch between StartPos objects.", "Level", "StartPosSwitcher.cpp", {
        FeatureOption("Reset Camera", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Show Label", "Control registered by the source project; its individual description is not specified.", {
            FeatureOption("Label Scale", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Opacity Modifier", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Label Color", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Show Buttons", "Control registered by the source project; its individual description is not specified.")
        })
    }));
    items.append(FeatureInfo("Level", "Stop Triggers On Death", "The source file registers this option but does not provide a dedicated description.", "Level", "StopTriggersOnDeath.cpp"));
    items.append(FeatureInfo("Level", "0% Practice Completion", "Treats completions from 0% in Practice Mode as Normal Mode completions", "Level", "ZeroPercentPractice.cpp"));

    // ---- Player ----
    items.append(FeatureInfo("Player", "Auto Kill", "Kills the player at a certain time or percentage.", "Player", "AutoKill.cpp", {
        FeatureOption("Kill at Percentage", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Kill at Time", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Player", "AutoClicker", "Clicks periodically when playing levels. Applies to both the level editor and actual levels.", "Player", "Autoclicker.cpp", {
        FeatureOption("Player 1", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Player 2", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Hold Interval", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Release Interval", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Player", "Click Teleport", "Teleport to the mouse cursor's position when right clicking.", "Player", "ClickTeleport.cpp"));
    items.append(FeatureInfo("Visual", "Custom Wave Trail", "Customize the wave trail color and size", "Player", "CustomWaveTrail.cpp", {
        FeatureOption("Scale", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Rainbow", "Control registered by the source project; its individual description is not specified.", {
            FeatureOption("Speed", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Saturation", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Value", "Control registered by the source project; its individual description is not specified.")
        }),
        FeatureOption("Custom color", "Control registered by the source project; its individual description is not specified.", {
            FeatureOption("Color", "Control registered by the source project; its individual description is not specified.")
        })
    }));
    items.append(FeatureInfo("Player", "Frame Stepper", "Allows you to step through the game frame by frame.", "Player", "FrameStepper.cpp", {
        FeatureOption("Step Key", "The keybind used to advance a single frame."),
        FeatureOption("Enable Hold", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Hold Delay", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Hold Speed", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Player", "Jump Hack", "Allows the player to infinitely jump in the air.", "Player", "JumpHack.cpp"));
    items.append(FeatureInfo("Visual", "Mute Level Audio On Death", "Mutes all level audio (Music + SFX) on player death. (Created by RayDeeUx)", "Player", "MuteLevelAudioOnDeath.cpp"));
    items.append(FeatureInfo("Visual", "Mute Rewards SFX on Death", "Disables all rewards SFX (orbs, diamonds, keys) when the player dies. (Created by RayDeeUx)", "Player", "MuteRewardsSFX.cpp"));
    items.append(FeatureInfo("Visual", "No Death Effect", "Disables the player's death effect.", "Player", "NoDeathEffect.cpp"));
    items.append(FeatureInfo("Visual", "No Ghost Trail", "Disables player ghost trail triggers.", "Player", "NoGhostTrail.cpp"));
    items.append(FeatureInfo("Visual", "No Hide Trigger", "Keeps the player visible.", "Player", "NoHideTrigger.cpp"));
    items.append(FeatureInfo("Visual", "No Platformer Jump Anim", "Disables the squishing animation when jumping in place inside platformer levels. Applies to both the level editor and actual levels. (Created by RayDeeUx)", "Player", "NoPlatformerJumpSquish.cpp"));
    items.append(FeatureInfo("Visual", "No Respawn Flash", "Removes the blinking effect on respawn.", "Player", "NoRespawnFlash.cpp"));
    items.append(FeatureInfo("Visual", "No Robot Fire", "Disables the robot's fire when jumping.", "Player", "NoRobotFire.cpp"));
    items.append(FeatureInfo("Visual", "No Spider Dash", "Disables the spider dash trail.", "Player", "NoSpiderDash.cpp"));
    // No Trail / Always Show Trail are two independent toggles, not parent+misc
    items.append(FeatureInfo("Visual", "No Trail", "Force the player trail off.", "Player", "NoTrail.cpp"));
    items.append(FeatureInfo("Visual", "Always Show Trail", "Always shows the trail.", "Player", "NoTrail.cpp"));
    items.append(FeatureInfo("Visual", "No Vehicle Particles", "Hides vehicle particles.", "Player", "NoVehicleParticles.cpp"));
    items.append(FeatureInfo("Player", "Noclip", "Disables player death.", "Player", "Noclip.cpp", {
        FeatureOption("Player 1", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Player 2", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Accuracy Limit", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Death Limit", "Control registered by the source project; its individual description is not specified."),
        FeatureOption("Noclip Tint", "Control registered by the source project; its individual description is not specified.", {
            FeatureOption("Tint Color", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Tint Opacity", "Control registered by the source project; its individual description is not specified."),
            FeatureOption("Tint Time", "0 for instant.")
        })
    }));
    items.append(FeatureInfo("Player", "Respawn Delay", "The source file registers this option but does not provide a dedicated description.", "Player", "RespawnDelay.cpp"));
    items.append(FeatureInfo("Player", "Show Trajectory", "Shows where the player will be if they click/don't click.", "Player", "ShowTrajectory.cpp", {
        FeatureOption("Iterations", "Control registered by the source project; its individual description is not specified.")
    }));
    items.append(FeatureInfo("Visual", "Solid Wave Trail", "Makes the player wave trail a solid color", "Player", "SolidWaveTrail.cpp"));

    // ---- Recorder (flat settings panel, not a toggle+misc feature) ----
    items.append(FeatureInfo("Recorder", "Start Recording", "Starts recording the current level session.", "Recorder", "Recorder.cpp"));
    items.append(FeatureInfo("Recorder", "Stop Recording", "Stops the active recording.", "Recorder", "Recorder.cpp"));
    items.append(FeatureInfo("Recorder", "Framerate", "Sets the output video frame rate.", "Recorder", "Recorder.cpp"));
    items.append(FeatureInfo("Recorder", "Endscreen Duration", "Sets how long the end screen remains in the recording.", "Recorder", "Recorder.cpp"));
    items.append(FeatureInfo("Recorder", "Bitrate", "Sets the output video bitrate.", "Recorder", "Recorder.cpp"));
    items.append(FeatureInfo("Recorder", "Resolution X", "Sets the output video width.", "Recorder", "Recorder.cpp"));
    items.append(FeatureInfo("Recorder", "Resolution Y", "Sets the output video height.", "Recorder", "Recorder.cpp"));
    items.append(FeatureInfo("Recorder", "Codec", "Selects the video codec.", "Recorder", "Recorder.cpp"));
    items.append(FeatureInfo("Recorder", "Hardware Acceleration", "Selects the hardware-acceleration backend.", "Recorder", "Recorder.cpp"));
    items.append(FeatureInfo("Recorder", "Audio Mode", "Selects how audio is handled in the recording.", "Recorder", "Recorder.cpp"));

    // ---- Shortcuts (flat list of action buttons) ----
    items.append(FeatureInfo("Shortcuts", "Show Options", "Opens the in-game options menu.", "Shortcuts", "Shortcuts.cpp"));
    items.append(FeatureInfo("Shortcuts", "Uncomplete Level", "Clears the current level's completion state.", "Shortcuts", "Shortcuts.cpp"));
    items.append(FeatureInfo("Shortcuts", "Restart Level", "Restarts the current level.", "Shortcuts", "Shortcuts.cpp"));
    items.append(FeatureInfo("Shortcuts", "Toggle Practice Mode", "Switches practice mode on or off.", "Shortcuts", "Shortcuts.cpp"));
    items.append(FeatureInfo("Shortcuts", "Place Checkpoint", "Places a practice checkpoint.", "Shortcuts", "Shortcuts.cpp"));
    items.append(FeatureInfo("Shortcuts", "Remove Checkpoint", "Removes a practice checkpoint.", "Shortcuts", "Shortcuts.cpp"));
    items.append(FeatureInfo("Shortcuts", "Save Folder", "Opens the mod's save folder.", "Shortcuts", "Shortcuts.cpp"));

    return items;
}

#endif
