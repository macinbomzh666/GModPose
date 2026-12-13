# Settings and usage

GModPose is a standalone SKSE plugin for 64-bit Skyrim SE and AE. Use the
matching SKSE and Address Library for your runtime. XPMSSE is optional.
The Face Poser gaze sliders use [Mfg Fix NG](https://www.nexusmods.com/skyrimspecialedition/mods/133568).

## Installation

Open `GModPose.zip` in your mod manager and choose **Standalone** for local
posing or **PlayerHub** for optional sharing, chair detachment, and refresh.
Sharing uses PlayerHub 3.2.0 or newer.
See the [sharing and upgrade instructions](install/README-sharing.txt)
for seated posing and upgrades from the former Pandora build.

## Optional launcher

Choose **GModPose** in Risa's All In One Menu to open the editor. If Risa
manages the shortcut, exclude GModPose in Risa to use the editor key again.
The guide and settings show the Risa launcher key for exiting posing
while Risa controls the shortcut. Change that key in Risa.
Your saved binding and the controls inside the editor stay unchanged.
With Risa absent or incompatible, the editor key works normally.

## Default controls

| Input | Action |
| --- | --- |
| Apostrophe | Open or exit the pose editor |
| Mouse and WASD | Look and move the camera |
| Left click and drag | Move a handle |
| Right click and drag | Rotate a handle |
| Mouse wheel while holding a handle | Adjust depth or roll |
| Arrows and Space/Ctrl | Slide, raise, or lower the whole pose |
| Left Alt | Toggle Nudge mode |
| Backslash | Toggle Mirror mode |
| Middle click on the chest, hand, or face circle | Open Body, Finger, or Face Poser |
| Comma / Period | Undo / redo |
| Semicolon | Open or close settings |

In Nudge mode, click an aimed handle to latch its beam. The mouse moves
the camera. Arrows and Space/Ctrl edit the latched handle, and the opposite
mouse button switches between movement and rotation. Press Alt again to exit.

In Finger Poser, drag a triangle toward the palm to curl or sideways to
spread. Hover over a triangle and scroll to twist that joint.

## Preferences and presets

The editor reads and saves settings in `Data/SKSE/Plugins/GModPose.ini`.
The Settings panel covers key bindings, rotation sensitivity, yaw, pitch,
and roll inversion, breathing movement, and shortcut guide placement.

Moving a wrist or ankle preserves its bend relative to the forearm or calf.
Torso edits pin supported feet and carry raised feet with the body. Head
turns share some rotation with the neck.
An ankle diamond has a short bar underneath when the foot is supported.
During a torso drag, the bar shows which feet the grip keeps planted.

Khajiit, Argonians, and custom races with compatible tails get tail diamonds.
Drag or rotate the tip to solve the whole tail in a smooth arc. The solver
favors arcs that clear the torso and thighs. Rotating keeps the tip in place
and guides the last segment. Drag a middle diamond to bend around the
fixed tip, or hold the rotate binding and scroll to twist that segment.
The tail stays attached to the pelvis.

A visible drawn weapon has a rotation-only triangle. Right-drag or use the
amber Nudge beam to rotate the weapon independently of the hand. Sheathed
weapons and raised fists have no weapon triangle.

See the [pose format](pose.schema.json) and the [face pose format](face-pose.schema.json).
