# Feral Faith

**Project Lead & Gameplay Programmer · Unreal Engine 5.7 · C++ · Local multiplayer · About 4 months**

Two players enter the same procedurally generated dungeon on separate halves of the screen. One plays a raccoon mage, the other a red panda mage. Each fights through rooms and collects upgrades. In the final arena the split disappears, and the two builds face each other in a duel.

[**Download for Windows (487 MiB)**](https://github.com/niklasliam/Feral-Faith/releases/download/showcase-2026/Feral-Faith-Windows.zip) · [**Team trailer (1:11)**](https://github.com/niklasliam/Feral-Faith/releases/download/showcase-2026/Feral-Faith-Trailer.mp4) · [**Studio website**](https://kafkaesquestudios.com/) · [**Production notes (PDF)**](Production-Notes.pdf) · [**My C++ work**](Code)

![Two players fighting through parallel rooms in split-screen, followed by their duel in a shared arena](media/gameplay.gif)

## Leading a team of twelve

I directed Feral Faith during my fourth semester and was one of four programmers. I coordinated the project with my co-lead in sound design. Our team also included three artists, two content and marketing creators, a composer and a VFX artist responsible for the trailer.

We planned around one goal. Two players had to be able to finish their dungeon runs and face each other on the same screen. We kept online play out of scope and used variations of regular enemies for the mini-bosses. Our lead programmer handled technical direction.

[Read the three-page production notes](Production-Notes.pdf) for the milestone plan, how we divided the work and what I would change about the handoff between gameplay and marketing.

## Player controls and combat

[Player character](Code/Source/FF_PlayerCharacter.cpp) · [Character header](Code/Source/FF_PlayerCharacter.h) · [All systems](Code/Directory.md) · [78 commits and asset changes](Code/History.md)

I used separate input vectors for movement and aim. A player can back away from an enemy while shooting at it. Releasing the firing input lets movement control the character’s facing again.

## From split-screen to a duel

When the players enter the arena, both controllers switch to a shared camera. I [saved each player's original channel](Code/ArenaTransition.cpp) before moving them onto the same gameplay channel. That lets the defeat logic identify the winner even after the switch.

| During the dungeon run | During the final duel |
| --- | --- |
| [![Separate rooms and player stats in split-screen](media/split.jpg)](media/split.jpg) | [![Both players firing across a shared arena](media/duel.jpg)](media/duel.jpg) |
| The defeated player stops moving and shooting. A [countdown](Code/RespawnCountdown.cpp) appears on their side of the screen. Respawning restores health and control. | The losing player stops. The game identifies the winner by player channel, zooms in and plays the victory animation. |

[Read the death and respawn logic](Code/DeathAndRespawn.cpp) · [See the transition and pause controls](Code/PauseAndArena.cpp)

## Other systems I worked on

- **[Shooting](Code/MovementAndShooting.cpp) and [projectiles](Code/Archive/43a5a7d/FF_Projectile.cpp)** — The character turns toward the aim direction and checks the fire-rate cooldown. The linked prototype shows how I handled projectile launch and overlap events before the team expanded the system.
- **[Damage](Code/Damage.cpp) and [hit feedback](Code/DamageFeedback.cpp)** — I worked on health changes, hit events and temporary invulnerability. A timer flashes the character mesh to make that state visible.
- **[Main menu](Code/MainMenu.cpp) and [pause menu](Code/PauseMenu.cpp)** — I implemented menu navigation, audio and graphics panels, and confirmation screens. Returning to the main menu removes the second local player before the level loads.

## Play on Windows

1. Download **Feral-Faith-Windows.zip** from the [release](https://github.com/niklasliam/Feral-Faith/releases/tag/showcase-2026) and extract the entire archive.
2. Open the **Feral Faith** folder and run **FeralFaith.exe**. Keep the **AwesomeProject** and **Engine** folders next to the launcher.
3. Play locally with a second player. The Unreal Editor is not required.

## Credits and source

Feral Faith was created by Kafkaesque Studios, our student team. The trailer and gameplay captures show the team's work. The original Unreal project stays private. The [implementation notes](Code/README.md) distinguish my work from shared systems and earlier prototypes.
