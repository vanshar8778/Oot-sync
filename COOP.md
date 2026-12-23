# Ship of Harkinian co-op build (synced enemies and bosses)

This is Ship of Harkinian 9.3.2 with Anchor co-op extended so that players in the same room share:

- **Enemies**: same positions and health. Anyone's hits and kills count for everyone.
- **Common enemies** (Deku Babas, Withered Deku Babas, Keese, Skulltulas, Deku Scrubs, Tektites, Octoroks, Like Likes, Moblins, Dodongos, Baby Dodongos, Beamos, Guays, Biris, Gohma larvae, Wallmasters, Stalchildren, Leevers, Armos, Anubis, Bubbles, Torch Slugs, Poes, Shell Blades, Peahats, Stingers and Gerudo fighters, plus the fork's Stalfos, Lizalfos, Wolfos, Redeads, Iron Knuckles, Freezards, Baris and Dead Hands): same state and animation for everyone, so they can be hit on any screen. Grabs (Like Like, Wallmaster) stay with the Link they grabbed. A Poe's soul and a Gerudo's key are each player's own.
- **Spawned enemies**: Stalchildren at night in Hyrule Field, Leevers in the desert and fields, and other enemies that spawners make during play. Each game still spawns them around its own Link, and everyone else sees and fights the same ones.
- **Ganondorf's light ball**: one ball for everyone. He throws it at the nearest Link and returns it to whoever hit it back last; anyone can hit it back, and it can only stun him once. **Ganon** goes after the nearest Link.
- **Bosses and mini-bosses**: all ten dungeon bosses plus Big Octo, the Poe Sisters, Flare Dancer, Iron Knuckles, Stalfos, Lizalfos, Dead Hand and Gerudo fighters. The fight is shared: same moves, same health, anyone's hits count, and the boss goes after the nearest Link. Each game fires its own copy of an attack at the same moment, aimed at its own Link, so a projectile can only hurt the Link on that screen. Each player sees the intro and death cutscene in their own game.
- **Dark Link** copies whichever Link he's fighting, so each player fights their own; damage and the defeat are shared.
- **Props**: push blocks, pots, bushes, rocks, wooden crates (small and large) and golden gauntlet blocks. Pulling a grave, cutting a sign and playing the Song of Time at a block happen for everyone. Cuccos wander and fly the same for everyone (one you're holding is yours until you throw it). Bombable and hammerable boulders break for everyone, and the rolling Gorons on Death Mountain and in Goron City roll the same for everyone.
- **Bombs**: you see other players' bombs and bomb-flower bombs, and their explosions. Whether bombs (and swords) hurt other players is the room's PvP setting.
- **Lit Deku sticks and torches**: you see a player's lit stick, and a torch anyone lights is lit for everyone.
- **Fire Temple**: the lava platforms, Flare Dancer's elevator, the hookshot lift, the chasing fire wall, the spinning and timed fire statues, and the big statue you push. Walk-up fire statues show their flames for whoever sets them off. Hammer totems, hammer pillars and steps, and bombable walls go down for everyone.
- **Water Temple**: the water level, Spikes, and bombable walls. Moving platforms and gates follow the water level and switches, which are shared.
- **Locked doors**: a door someone unlocks is unlocked for everyone (the key comes off everyone's shared count once).
- **Gerudo Training Ground**: the eye statues (shots from different players add up), the spinning floor, the locked doors in the maze.
- **Other dungeons**: moving and dropping platforms, elevators and lifts (Deku Tree, Dodongo's Cavern, Jabu-Jabu, Forest, Shadow, Spirit, Ganon's Castle), the Shadow Temple's boat, scythes, guillotines and invisible platforms, the Spirit Temple's rolling boulder, sliding walls and sun mirrors, pushed ice blocks, the Forest Temple's spinning walls. Webs, red ice, bombable rocks, Dodongo's Cavern's stairs, the Spirit Temple's statue face and skull walls go for everyone when one player clears them.
- **Death Mountain's falling rocks**: each game drops them around its own Link, and everyone sees and can be hit by all of them.
- **Cutscenes**: when someone sets off a story cutscene (feeding Jabu-Jabu, the Deku Tree, Darunia, the windmill, Great Fairies, songs and so on), everyone else in that room who isn't busy gets pulled into it too. If the cutscene would take that player somewhere else, it just ends for the others. Blue warps, owl flights and horse jumps stay with whoever took them.
- **Story NPCs**: King Zora moves aside for everyone when anyone shows him the letter (and everyone's letter turns back into a bottle). Jabu-Jabu opens his mouth for everyone. Whoever carries Princess Ruto carries her on everyone's screen, and nobody else can pick her up until she's set down.
- **Time of day**: the room owner's clock is everyone's clock. Sun's Song or sleeping at an inn changes it for everyone.
- **Progress**: items, keys, flags, switches, torches and silver rupees, as stock Anchor does, plus merging saves instead of overwriting them.

How it works: in each room, whoever has been there longest runs the enemies, and everyone else follows. If that player leaves or their game freezes, the next-longest player takes over.

## Joining

Everyone in the room **must use this exact build**. Anchor ignores players on a different build.

1. Extract the zip into your existing Ship of Harkinian folder, replacing `soh.exe` and `soh.o2r`. That keeps your `oot.o2r`, saves and settings. (You can keep a backup copy of the old folder.)
2. Start `soh.exe`, open **Settings → Network → Anchor**, enter your name and the group's **Room ID**, and click **Enable**.
3. Load your save. You can teleport to other players from the Anchor room window, or from **Co-op Tools** in the Anchor menu, which can also pour out a bottle you're stuck with.

The default server (`anchor.hm64.org`) works as is. You don't need to host anything.

Room settings (room owner only): **Sync Enemies & Push Blocks** is on by default. If enemy sync ever misbehaves, the owner can turn it off there and keep the rest of co-op.

## Known rough edges

- Players only sync with others in the same version of an area: same age (child or adult) and, now that time is shared, the same time of day.
- The rest of the enemies (Spikes, Flying Pots and floor tiles, Shaboms, Skullwalltulas, Tailpasarans, Floormasters, and Big Poes) follow the room owner's position but run their own behavior, so their animations can look off on other screens.
- Two players together in Hyrule Field at night get both games' Stalchildren, so more of them than in single player.
- Things spawned during play that aren't in a room's spawn list (most projectiles, some summoned enemies) are still per-player.
- A player who joins a room in the middle of a fight follows the fight already in progress.
- Cutscenes that start while loading into an area, or that load a new area to play, are still each player's own.
- Brief lag can make enemies snap to where the room owner has them.

## Credits

- Ship of Harkinian: HarbourMasters.
- Anchor and its relay server: garrettjoecox.
- Actor, boss and world sync: ported from sh1ftmaker's Ship of Harkinian web edition (`soh/soh/Network/Anchor/ActorSync.cpp`, `WorldSync.cpp`). Desktop fixes in this build:
  - Animations are sent by resource name instead of a memory address.
  - Disconnect clean-up runs on the game thread.
  - Room ownership is handed over when the owner leaves.
