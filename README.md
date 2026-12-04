# About this hack

This hack ports features from **Pokémon R.O.W.E. 1.9.4**. Credit to its creators.

New areas in Hoenn:
- **Route 135**, a new sea route from Route 109 to Southern Island.
- **Route 136**, a forest route leading west out of Littleroot Town, and **Route 137**, which runs south from it along the coast to Dewford Town and Routes 106/107.
- **Oath Woods**, a forest off Route 136 where the Swords of Justice meet Keldeo.
- **Littleroot Meadows**, a small flower meadow just south of Littleroot Town.
- **Petalburg Woods East**, a woodland with a pond east of Petalburg Woods.
- **Meteor Falls 2F**, reached by ladder from Meteor Falls 1F, with an exit onto the mountain peak of Route 115.
- **Scorched Slab B1F, B2F and B3F**, new lower floors below Scorched Slab.
- **Northwest Taiga**, a snowy forest reached from the north end of Route 115.
- **Dewford Dojo**, a new house in the southern part of Dewford Town (room ported from R.O.W.E.'s Battle Mart), with Pokémon training services: a shop selling all 21 Nature Mints, the Ability Capsule and the Iron Pill; an Ability Patch for 2 Yellow Shards (repeatable); Hyper Training for a Bottle Cap (all IVs become 31, Attack 31 or 0 by choice); and a Battle Girl who gives one training battle per day.

Expanded areas in Hoenn:
- **Route 115** extends 30 tiles north, with forest, a pond and a mountain peak that is only reached through Meteor Falls 2F. The mountain is redrawn across Routes 114 and 115.
- **Route 120** extends south to complete its lake, with a pond at the south end.
- **Meteor Falls B1F**: the chamber beyond the pond is enlarged.
- **Dewford Town** extends 7 tiles south, with a new house holding the Dewford Dojo.
- **Route 111**: the desert corridor north of Trainer Hill continues into a dead-end pocket.
- **Desert Underpass** has a new layout ported from R.O.W.E.
- **Mirage Island** is always present, and **Altering Cave** on Route 103 is always open.

Kanto and the Sevii Islands:
- **All of Kanto and the Sevii Islands**, converted from FireRed/LeafGreen and linked to Hoenn by ferry (Slateport/Lilycove to Vermilion and the Sevii harbors). The Sevii Islands open after the 8th Hoenn badge; Kanto opens after the Hoenn League.
- **Victory Road 3F North**, a new cave room through the north-west corner of Kanto's Victory Road 3F.
- **Route 6**: a flower garden east of the Underground Path house, behind two Cut trees.
- **Three Island Berry Forest West**, a new forest area joined to the west side of Berry Forest.
- **Viridian Forest East**, a forest area east of Viridian Forest.

Other locations:
- **Spear Pillar**, reached through a portal at the Indigo Plateau.

# About `pokeemerald-expansion`

![Gif that shows debugging functionality that is unique to pokeemerald-expansion such as rerolling Trainer ID, Cheat Start, PC from Debug Menu, Debug PC Fill, Pokémon Sprite Visualizer, Debug Warp to Map, and Battle Debug Menu](https://github.com/user-attachments/assets/cf9dfbee-4c6b-4bca-8e0a-07f116ef891c) ![Gif that shows overworld functionality that is unique to pokeemerald-expansion such as indoor running, BW2 style map popups, overworld followers, DNA Splicers, Gen 1 style fishing, OW Item descriptions, Quick Run from Battle, Use Last Ball, Wild Double Battles, and Catch from EXP](https://github.com/user-attachments/assets/383af243-0904-4d41-bced-721492fbc48e) ![Gif that shows off a number of modern Pokémon battle mechanics happening in the pokeemerald-expansion engine: 2 vs 1 battles, modern Pokémon, items, moves, abilities, fully customizable opponents and partners, Trainer Slides, and generational gimmicks](https://github.com/user-attachments/assets/50c576bc-415e-4d66-a38f-ad712f3316be)

<!-- If you want to re-record or change these gifs, here are some notes that I used: https://files.catbox.moe/05001g.md -->

**`pokeemerald-expansion`** is a GBA ROM hack base that equips developers with a comprehensive toolkit for creating Pokémon ROM hacks. **`pokeemerald-expansion`** is built on top of [pret's `pokeemerald`](https://github.com/pret/pokeemerald) decompilation project. **It is not a playable Pokémon game on its own.**

# [Features](FEATURES.md)

**`pokeemerald-expansion`** offers hundreds of features from various [core series Pokémon games](https://bulbapedia.bulbagarden.net/wiki/Core_series), along with popular quality-of-life enhancements designed to streamline development and improve the player experience. A full list of those features can be found in [`FEATURES.md`](FEATURES.md).

# [Credits](CREDITS.md)

 [![](https://img.shields.io/github/all-contributors/rh-hideout/pokeemerald-expansion/upcoming)](CREDITS.md)

If you use **`pokeemerald-expansion`**, please credit **RHH (Rom Hacking Hideout)**. Optionally, include the version number for clarity.

```
Based off RHH's pokeemerald-expansion 1.17.2 https://github.com/rh-hideout/pokeemerald-expansion/
```

Please consider [crediting all contributors](CREDITS.md) involved in the project!

# Choosing `pokeemerald` or **`pokeemerald-expansion`**

- **`pokeemerald-expansion`** supports multiplayer functionality with other games built on **`pokeemerald-expansion`**. It is not compatible with official Pokémon games.
- If compatibility with official games is important, use [`pokeemerald`](https://github.com/pret/pokeemerald). Otherwise, we recommend using **`pokeemerald-expansion`**.
- **`pokeemerald-expansion`** incorporates regular updates from `pokeemerald`, including bug fixes and documentation improvements.

# [Getting Started](INSTALL.md)

❗❗ **Important**: Do not use GitHub's "Download Zip" option as it will not include commit history. This is necessary if you want to update or merge other feature branches.

If you're new to git and GitHub, [Team Aqua's Asset Repo](https://github.com/Pawkkie/Team-Aquas-Asset-Repo/) has a [guide to forking and cloning the repository](https://github.com/Pawkkie/Team-Aquas-Asset-Repo/wiki/The-Basics-of-GitHub). Then you can follow one of the following guides:

## 📥 [Installing **`pokeemerald-expansion`**](INSTALL.md)
## 🏗️ [Building **`pokeemerald-expansion`**](INSTALL.md#Building-pokeemerald-expansion)
## 🚚 [Migrating from **`pokeemerald`**](INSTALL.md#Migrating-from-pokeemerald)
## 🚀 [Updating **`pokeemerald-expansion`**](INSTALL.md#Updating-pokeemerald-expansion)

# [Documentation](https://rh-hideout.github.io/pokeemerald-expansion/)

For detailed documentation, visit the [pokeemerald-expansion documentation page](https://rh-hideout.github.io/pokeemerald-expansion/).

# [Contributions](CONTRIBUTING.md)
If you are looking to [report a bug](CONTRIBUTING.md#Bug-Report), [open a pull request](CONTRIBUTING.md#Pull-Requests), or [request a feature](CONTRIBUTING.md#Feature-Request), our [`CONTRIBUTING.md`](CONTRIBUTING.md) has guides for each.

# [Community](https://discord.gg/6CzjAG6GZk)

[![](https://dcbadge.limes.pink/api/server/6CzjAG6GZk)](https://discord.gg/6CzjAG6GZk)

Our community uses the [ROM Hacking Hideout (RHH) Discord server](https://discord.gg/6CzjAG6GZk) to communicate and organize. Most of our discussions take place there, and we welcome anybody to join us!
