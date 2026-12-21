# Gameplay code guide

These excerpts come from the private Unreal Engine 5.7 project at `f3cc75a`. I selected my method bodies from shared classes using the Git history. Class declarations, some signatures and surrounding systems were developed with the other programmers. The excerpts require the original project and Blueprint assets to compile.

## Why the same hit can lead to two outcomes

1. [Damage.cpp](Damage.cpp) shows my part of the stats component. After the shared invulnerability check passes, it enables hit audio, subtracts health, broadcasts the hit and starts the protected state. The team’s timer code is omitted.
2. [DamageFeedback.cpp](DamageFeedback.cpp) shows the character side. A repeating timer toggles mesh visibility every 0.1 seconds. Starting the effect twice would create competing timers, so the code checks the current timer first. Stopping it explicitly restores visibility.
3. [DeathAndRespawn.cpp](DeathAndRespawn.cpp) handles zero health. Both branches disable movement and shooting. During a run, the respawn widget belongs to the affected local player. In the arena, the original player channel identifies the opponent who won. That character becomes the camera target and plays the victory animation.

4. [RespawnCountdown.cpp](RespawnCountdown.cpp) follows the timer back to the owning player. When the run ends, the game mode can cancel pending respawns across all player channels.

## Reading the input and UI code

| Source | What to look for |
| --- | --- |
| [MovementAndShooting.cpp](MovementAndShooting.cpp) | Movement and aim use separate vectors. While firing, quaternion interpolation turns the character toward the aim direction. The fire-rate stat controls the delay between shots. |
| [PauseAndArena.cpp](PauseAndArena.cpp) | Switching input modes, controlling cursor visibility and adding the arena transition to the shared viewport. |
| [MainMenu.cpp](MainMenu.cpp) | Setting up button bindings and switching between audio and graphics panels. |
| [PauseMenu.cpp](PauseMenu.cpp) | Confirming a return to the main menu removes the second local player before loading the level. Cancelling returns to the first panel. |

The full projectile implementation, level generation, enemy systems and game mode remain in the team repository.

For readability, I omitted debug logging and an unused UI block. Method names follow the original project.

