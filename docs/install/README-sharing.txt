GModPose and PlayerHub

Install GModPose.zip with a mod manager and choose a FOMOD option.
Use the matching SKSE and Address Library for Skyrim 1.5.97 or Steam
1.6.640, 1.6.1170, and 1.7.104. GOG 1.6.1179 is available for testing.
Standalone keeps native seated posing and disables pose sharing and refresh.
PlayerHub enables sharing, chair detachment, and refresh. With PlayerHub 3.2.0
or newer, GModPose opens a pose window during editing outside furniture and
closes it on exit. This covers standing and weapon-drawn poses.

Both options support Risa's All In One Menu. Choose GModPose to open the
editor. If Risa manages the shortcut, exclude GModPose in Risa to use the
editor key again. The saved binding and in-editor controls stay unchanged.

If upgrading from a PlayerHub option that shipped a Pandora patch, replace the old mod so
its GModPose Sharing patch and animation files are removed. Clear the old
generated Pandora output and regenerate with your remaining patches enabled.
If no mods need generated behaviors, remove the old generated output.
If you keep an old Standalone INI when switching to PlayerHub, set
[PlayerHub] Enabled=1, DetachSeatedPose=1, and PeriodSeconds=3.

For compatible chairs and benches, GModPose captures the seated pose, lets
Skyrim play its normal exit, then restores the visible pose at the chair.
PlayerHub 3.2.0 blocks custom skeletons while Skyrim still reports furniture
occupancy. The editor temporarily reserves your chair marker on Steam Skyrim
1.6.640, 1.6.1170, and 1.7.104. Skyrim 1.5.97 uses normal NPC access to the chair.
Set [PlayerHub] DetachSeatedPose=0 to stay seated and edit locally. Crafting
furniture stays local. Mounted posing is unavailable.

PlayerHub can suppress identical checkpoints and omit the pose from the
initial snapshot sent to late arrivals. GModPose nudges the shared skeleton
by up to 1/30 of a unit every three seconds by default. The nudge follows
the camera's line of sight when it fits. PeriodSeconds and Resolution in
SKSE/Plugins/GModPose.ini control the refresh.
