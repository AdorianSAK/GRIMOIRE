# GRIMOIRE
### A Dungeon Master's Workstation

## 1. Purpose

GRIMOIRE is a command-driven tabletop RPG companion designed to assist Game Masters during preparation and gameplay.

Its primary purpose is to manage game information, automate bookkeeping, track entities and resources, and provide quick access to rules and documentation without unnecessarily interrupting the flow of a session.

GRIMOIRE is not a campaign manager, nor is it intended to replace the Game Master. It is a flexible workstation that allows the GM to maintain control over their game while delegating repetitive calculations and record-keeping to the software.

## 2. Design Philosophy

### 2.1 The Game Master is authoritative

GRIMOIRE assists the GM but does not enforce how a game must be played.

The GM can create, modify, remove, and manipulate game entities and resources as necessary. The software provides consistency and convenience, not restrictions on the GM's decisions.

### 2.2 Collections are independent resources

Collections contain reusable definitions, templates, rules, and other resources.

They exist independently of individual Games and can be expanded, modified, cloned, imported, and exported.

### 2.3 Games are independent saved worlds

Each Game represents an independent, persistent world state, comparable to a videogame save slot.

A Game owns its actors, objects, encounters, world information, history, and other runtime data.

Games do not contain campaigns or depend on one another.

### 2.4 Instances are independent entities

Instances are created from Collection definitions and belong to individual Games.

Once instantiated, they can evolve independently of their original definitions. Changes to an instance must never unintentionally modify its source definition.

Instances can be modified, transferred, archived, recovered, exported, or permanently deleted.

### 2.5 Minimize bookkeeping

GRIMOIRE should avoid requiring the GM to maintain the same information in multiple places.

Related systems should remain synchronized automatically whenever possible. For example, inventory-backed resources must use inventory quantities as their source of truth.

### 2.6 Preserve gameplay flow

Commands should be concise, expressive, and consistent.

Operations should be accessible through different interfaces without duplicating their underlying logic.

### 2.7 Atomicity and consistency

An operation must either complete successfully or leave the Game unchanged.

Failed operations must not leave partially modified entities, inventories, resources, or other game data.

### 2.8 Extensibility

GRIMOIRE should support different RPG systems, custom rules, content collections, and future mechanics without requiring its fundamental architecture to be redesigned.

## 3. System Architecture

GRIMOIRE is organized around two independent environments: Collections and Games.

### 3.1 Collections

Collections are global repositories of reusable content. They exist independently of individual Games and provide the definitions and reference material used to populate them.

Collections may contain:

- Character definitions.
- Creature definitions (Bestiary).
- Item definitions.
- Troop definitions.
- Recipes and crafting definitions.
- Rules and reference documentation.

Definitions can be created, modified, cloned, imported, and exported.

#### Cloning

Cloning creates a new, independent definition based on an existing one.

The cloned definition:
- Receives its own unique identity.
- Contains a complete copy of the source definition's properties.
- Can be modified without affecting its source.
- Retains provenance identifying its origin.

There are no permanent inheritance dependencies between cloned definitions.

### 3.2 Games

A Game is an independent, persistent world state, comparable to a videogame save slot.

Each Game manages its own:
- Actor instances.
- Object instances.
- Encounters and combat state.
- World information.
- History.
- Trash.

Instances belong to their respective Games and cannot affect instances in other Games.

Multiple Games may contain entities with identical display names. Internal identities must remain unique.

### 3.3 Separation of Collections and Games

Collections provide reusable definitions. Games contain independent instances created from those definitions.

Using a definition to create an instance must never modify the original definition.

Modifying an instance must never unintentionally modify its source definition.

Exporting an instance creates a new Collection definition, preserving its provenance while allowing the GM to decide which instance properties should be included.

Deleting a Game must not delete or modify its Collections.

#### Multiple Collection Libraries

GRIMOIRE should eventually support multiple independent Collection libraries.

This will allow users to organize and maintain different RPG systems, homebrew content, personal creations, and third-party content packs independently.

Examples:

- D&D 5e
- Pathfinder
- Homebrew
- Personal Collections
- Third-party content packs

Multiple libraries should be able to coexist without unintentionally modifying or conflicting with one another.

This functionality is planned for a future implementation milestone.

## Definitions and Instances

GRIMOIRE distinguishes between reusable definitions and independent instances.

### Definitions

A Definition is a reusable blueprint stored in a Collection.

Examples include:
- A Goblin definition in the Bestiary.
- An Iron Sword definition in the Item Collection.
- A character definition in the Character Collection.
- A Skeleton Squad definition in the Troop Collection.

Definitions describe the properties and capabilities of something before it is introduced into a Game.

### Instances

An Instance is an independent entity created from a Definition and stored within a specific Game.

When a Definition is instantiated, GRIMOIRE creates an independent snapshot of its properties.

Changes made to the original Definition must not automatically affect existing Instances. Likewise, modifying an Instance must never unintentionally modify its source Definition.

Each Instance belongs to its Game and maintains its own identity and state.

Examples:
- Goblin_A and Goblin_B can originate from the same Goblin definition.
- Each Goblin has independent HP, initiative, conditions, inventory, and other properties.
- Albor's Iron Sword can have different properties from another Iron Sword instance, such as enchantments, durability, or ownership.

### Cloning Definitions

Definitions can be cloned to create new, independent Definitions.

Cloning must:
- Create a new unique identity.
- Copy the source Definition's properties.
- Preserve information about the source Definition.
- Allow unrestricted modification of the new Definition.
- Avoid maintaining a live dependency on the original.

A cloned Definition is independent. Future changes to its source must not propagate into it.

Cloning a clone is also permitted.

### Instance Modification

Instances are not restricted to temporary gameplay changes.

The GM may permanently modify an Instance's properties during a Game. These modifications belong exclusively to that Instance.

For example, a Goblin might acquire new abilities, mutations, equipment, or permanent stat changes. Its original Bestiary Definition remains untouched.

### Exporting Instances

An Instance can be exported into a Collection as a new Definition.

The GM decides which properties should be included in the exported Definition.

Temporary gameplay state and Game-specific information should not be included automatically. For example, current HP, temporary conditions, carried currency, and individual inventory contents should be treated separately from reusable defining properties.

Exporting an Instance must never modify or remove the original Instance.

### Identity and Provenance

Every Definition and Instance must have a unique internal identity independent of its display name.

Display names are intended for human interaction and may be changed or reused. Internal identities ensure that renaming an entity does not break its references or historical records.

GRIMOIRE should also preserve provenance: information describing where an entity originated and how it was created or modified.

Provenance is historical information, not a live inheritance relationship.

## Actors and Objects

GRIMOIRE organizes Game entities into two broad families: Actors and Objects.

Both originate from Definitions stored in Collections and become independent Instances when introduced into a Game.

### Actors

An Actor represents an entity capable of acting within the Game.

Examples include:
- Player characters.
- Creatures and monsters.
- NPCs.
- Companions.
- Summoned entities.

Actors share a common foundation of properties and capabilities, such as:
- Identity and descriptive information.
- Attributes and statistics.
- Hit points.
- Conditions and status effects.
- Inventory.
- Resources and abilities.

Not every Actor is a Player Character.

A Player Character is a specialized Actor with additional character-related properties, such as class, level, experience, background, and progression.

An Actor may acquire these additional properties without losing its original identity or characteristics. For example, a Goblin converted into a Player Character remains a Goblin while gaining the properties necessary to manage it as a character.

The system should favor composition and optional capabilities over rigid inheritance between entity types.

### Objects

An Object represents an entity that can be possessed, manipulated, consumed, equipped, transferred, or otherwise interacted with.

Examples include:
- Weapons and armor.
- Potions and consumables.
- Food and ingredients.
- Crafting materials.
- Ammunition.
- Quest items.
- Miscellaneous equipment.

Objects have properties appropriate to their purpose, such as weight, value, quantity, durability, effects, and equipment-related information.

An Object Instance may also have properties that differ from its original Definition.

For example, two Iron Sword Instances may share the same original Definition but have different durability, enchantments, or ownership.

### Inventory and Object Ownership

An Actor's inventory maintains references to the Objects it possesses.

Physical item quantities must have a single source of truth. Inventory quantities must not be duplicated by independent resource counters.

Objects may be:
- Added to or removed from an inventory.
- Transferred between Actors.
- Equipped or unequipped.
- Consumed.
- Destroyed.

Identical Objects may be represented as a quantity stack when their relevant properties and state are equivalent.

Objects with different individual properties or states must be represented as separate Instances when necessary.

### Shared Instance Management

Actors and Objects are both Game-specific Instances.

They share common lifecycle requirements, including:
- Unique internal identity.
- Provenance.
- Modification.
- History tracking.
- Removal and restoration through the Game's Trash system.

Their specialized properties and operations remain distinct.

## Future System: Crafting

GRIMOIRE should eventually support a crafting system that allows Actors to produce Objects using reusable recipes stored in Collections.

This system is planned for a future implementation milestone.

### Crafting Libraries and Recipes

Recipes are stored in dedicated Collection libraries.

Examples of libraries:
- Potions
- Forge
- Cook
- Paint

Examples of recipes:
- Minor Potion.
- Iron Dagger.
- Cake.
- Simple Potion.

A recipe describes:
- Required materials and quantities.
- Required tools or facilities, when applicable.
- Default properties of the resulting Object.
- Crafting duration, if applicable.
- Optional skill checks or other requirements.

### Crafting Operations

Crafting is initiated through the `craft` command.

Proposed syntax:

`craft <library> <recipe> <character> [options]`

GRIMOIRE checks whether the Actor meets the recipe requirements and possesses the required materials.

When an operation successfully starts, its required materials are consumed and committed to that operation.

A Crafting Operation is an independent Game entity. It records:
- Unique operation identity.
- Recipe used.
- Actor performing the crafting.
- Consumed materials.
- Current status.
- Resulting Object, when completed.

Crafting may complete immediately or remain pending when time is required.

### Crafting Lifecycle

The proposed command structure includes:

**Start crafting**

`craft potions minor Sidabras s`

Example response:

`Crafting potions minor from Sidabras on standby as cs01.`

**List pending operations**

`craft standing`

Displays crafting operations currently awaiting completion.

**Complete crafting**

`craft end cs01`

Completes the operation and creates the resulting Object Instance using the recipe's default properties.

**Complete with customization**

`craft end cs01 c`

Completes the operation and opens the resulting Object Instance in edit mode.

This allows the GM to customize the result before accepting it into the Game.

For example, a particularly successful crafting roll might justify increasing the healing capacity of a potion.

Customization affects only the resulting Instance, never the original recipe.

**Fail crafting**

`craft fail cs01`

Marks the operation as failed.

Consumed materials are not automatically returned. Refunds, alternative results, and other consequences may eventually be configurable through recipes or rules.

### Separation of Responsibilities

The crafting system must distinguish three separate concepts:

- **Recipe:** Defines what can be crafted, its requirements, and its default result.
- **Crafting Operation:** Tracks an individual attempt to produce something.
- **Resulting Instance:** Represents the actual Object produced by the operation.

This separation allows multiple Actors to use the same recipe independently and permits multiple simultaneous crafting operations.

### Design Principles

- Crafting must use existing Inventory and Object systems.
- Required materials must be consumed when crafting successfully enters its pending state.
- Materials committed to one operation cannot be reused by another.
- Failed operations must not accidentally create their intended results.
- Customization must never modify the original recipe.
- Pending operations must belong to their respective Games.
- Crafting operations and their outcomes should be recorded in Game History.

## Actor Capabilities and Conversion

Actors share a common foundation but may possess different capabilities depending on how they are used within a Game.

GRIMOIRE should favor composition and optional capabilities over rigid inheritance between Actor types.

### Shared Actor Foundation

Every Actor has a common set of properties and behaviors.

These may include:
- Identity and descriptive information.
- Attributes and statistics.
- Hit points.
- Conditions and status effects.
- Abilities.
- Inventory.
- Resources.
- History and provenance.

Not every Actor needs to use every available capability.

### Optional Capabilities

An Actor may possess additional capabilities that enable specialized management.

For example, Character capabilities provide the properties needed to manage an Actor as a Player Character.

These may include:
- Class and subclass.
- Level and experience.
- Background.
- Proficiency.
- Character progression.

Other capabilities may be introduced in the future without requiring changes to the fundamental Actor structure.

### Actor Conversion

An existing Actor may acquire additional capabilities through conversion.

Proposed command:

`actor convert <actor>`

Conversion adds the necessary properties and structures without replacing existing information.

For example, converting a Goblin into a Player Character makes Character capabilities available while preserving its original identity and properties.

Unassigned properties remain empty or use appropriate default values.

Conversion must not automatically assign a class, level, background, or other character progression choices.

### Capability and Classification

GRIMOIRE must distinguish between an Actor's classification and its capabilities.

- **Classification** describes what the Actor is.
- **Capabilities** describe how the Actor can be managed and what additional functionality is available to it.

An Actor may retain its original classification while acquiring additional capabilities.

For example, a Goblin converted into a Player Character remains classified as a Goblin.

This distinction prevents conversion from unintentionally changing an Actor's identity.

### Preservation and Reversibility

Adding capabilities must never erase or invalidate existing Actor properties.

Conversion should be non-destructive.

If capability removal is introduced in the future, it must account for any data or dependencies created while that capability was active. Removing a capability must not silently destroy unrelated Actor information.

## Inventory and Resources

GRIMOIRE separates physical inventory management from resource management while allowing both systems to interact.

### Inventory

An Actor's Inventory manages the Objects it possesses.

Inventory operations include:
- Adding and removing Objects.
- Transferring Objects between Actors.
- Equipping and unequipping equipment.
- Consuming Objects.
- Managing quantities and item stacks.
- Tracking weight and other inventory-related properties.

Physical Objects belong to an Actor's inventory or another appropriate Game location.

An inventory must maintain the actual quantities of physical Objects. These quantities must not be duplicated in independent resource counters.

### Resources

Resources represent quantities or capabilities that an Actor can use, consume, restore, or manage.

Examples include:
- Ki.
- Spell slots.
- Rage.
- Stamina.
- Ammunition.
- Arrows.
- Torches.

A Resource Pool maintains its current amount and maximum capacity.

For example:

`Ki: 2/4`

The Actor currently has 2 Ki points out of a maximum capacity of 4.

Resource operations include:
- Creating resource pools.
- Increasing maximum capacity.
- Consuming resources.
- Restoring resources.
- Setting current amounts.
- Listing available resources.

Proposed command structure:

`res create <actor> <resource> <amount> [options]`

`res grow <actor> <resource> <amount> [options]`

`res use <actor> <resource> <amount>`

`res restore <actor> <resource> <amount>`

`res set <actor> <resource> <amount>`

`res list <actor>`

### Resource Growth

Increasing a Resource Pool's maximum capacity may have different effects on its current amount.

Three behaviors are proposed:

- **Default:** Increase maximum capacity while preserving the current amount.
- **Fill (`f`):** Increase maximum capacity and fill the entire pool.
- **Bonus (`b`):** Increase maximum capacity and add the new capacity amount to the current amount.

For example, starting with a pool of `0/2`:

| Operation | Result |
|---|---:|
| `res grow Albor ki 1` | 0/3 |
| `res grow Albor ki 1 f` | 3/3 |
| `res grow Albor ki 1 b` | 1/3 |

These operations must respect the pool's maximum capacity and must not produce invalid states.

### Resource Categories

GRIMOIRE should support different kinds of Resource Pools.

**Abstract Resources**

These represent capabilities or quantities that do not require physical Objects.

Examples:
- Ki.
- Spell slots.
- Rage.
- Stamina.

Their quantities are managed directly by the Resource system.

**Inventory-Backed Resources**

These represent physical Objects that the Actor can consume or use through a convenient resource interface.

Examples:
- Arrows.
- Torches.
- Potions.
- Ammunition.

An Inventory-Backed Resource is bound to an inventory item.

The Resource interface displays and manipulates the actual inventory quantity rather than maintaining a separate counter.

### Inventory-Backed Resource Binding

Proposed commands:

`res create Albor 'arrows' 20`

`res bind Albor 'arrows' 'arrows'`

The first command creates a resource definition with a maximum capacity of 20.

The second binds it to the corresponding physical inventory item.

If Albor possesses 17 arrows, the Resource interface displays:

`Arrows: 17/20`

Using one arrow through the Resource interface removes one physical arrow from inventory.

Likewise, adding or removing arrows through inventory operations automatically updates the displayed Resource quantity.

For example:

- `res use Albor 'arrows' 1` reduces the inventory quantity by one.
- `item add Albor 'arrows' 5` increases the inventory quantity by five.
- `item del Albor 'arrows' 3` decreases the inventory quantity by three.

The Resource interface must always reflect the actual inventory quantity.

The maximum capacity is a Resource property, not an inventory restriction. An Actor may possess more physical items than the Resource Pool's maximum capacity.

### Unbinding Resources

A bound Resource may be disconnected from its inventory item.

Proposed commands:

`res unbind Albor 'arrows'`

Breaks the binding while preserving the current quantity as an independent Resource Pool.

`res unbind Albor 'arrows' e`

Breaks the binding and empties the Resource Pool.

The latter operation must not delete or consume the physical Objects remaining in inventory.

### Single Source of Truth

Inventory-backed Resources must never maintain an independent copy of physical inventory quantities.

Inventory remains the authoritative source of truth.

Resource operations affecting bound quantities must use the corresponding Inventory operations.

This prevents inconsistencies between the inventory and resource displays.

### Resource Independence

Resource Pools belong to individual Actor Instances.

Two Actors originating from the same Definition must have independent Resource Pools.

Consuming a resource from one Actor must never affect another Actor's resources.

### Design Principles

- Physical Objects are managed through Inventory.
- Abstract quantities are managed through Resources.
- Inventory-backed Resources are interfaces to physical inventory quantities, not duplicated counters.
- Resource operations must validate availability and capacity.
- Failed operations must leave the Game unchanged.
- Inventory and Resource changes must be recorded in Game History.

## Commands and Interface

### 1. Command-Driven Interface

GRIMOIRE will initially use a terminal-based, command-driven interface.

The command system should be concise and expressive, combining the efficiency of a Linux terminal with vocabulary that feels natural in a tabletop RPG environment.

Commands should be easy to remember, predictable, and consistent across the application.

The general structure is:

`<domain> <operation> <arguments> [options]`

- **Domain:** Identifies the system or category being addressed.
- **Operation:** Describes what the user wants to do.
- **Arguments:** Identify the target entities and provide required values.
- **Options:** Modify how an operation is performed.

For example:

```text
player add Albor
actor damage Goblin_A 3
item add Albor 'arrows' 10
res use Albor 'ki' 1
trash restore Skeleton_A
scroll magic_windwall
```

The entity name is an argument, not a command. This keeps the command vocabulary organized around operations rather than individual characters or objects.

### 2. Command Domains

Commands are grouped by responsibility.

Initial domains include:

| Domain | Responsibility |
|---|---|
| `player` | Player character operations |
| `actor` | General actor operations |
| `item` | Inventory and object operations |
| `res` | Abstract and inventory-backed resources |
| `troop` | Troop definitions and group operations |
| `game` | Game creation, selection, and management |
| `trash` | Recovering or permanently removing deleted instances |
| `scroll` | Searching and reading reference material |

Future systems may introduce additional domains, such as `craft` for crafting operations.

The command vocabulary can evolve as the application grows. Commands should remain consistent rather than introducing unrelated syntax for every new feature.

### 3. Arguments and Naming

Commands operate on entity names, values, and other parameters.

Names containing spaces can be enclosed in quotation marks:

```text
item add Albor 'Healing Potion' 2
scroll 'Armor Class'
```

Names are convenient identifiers for the GM, but they are not the actual identity of an entity. Every entity has an internal unique ID, allowing names to change without breaking references.

Aliases may be provided for frequently used operations:

```text
player rename Albor Blikz
player ren Albor Blikz
```

Both forms should invoke the same operation.

Optional flags may also be supported:

```text
player add Albor --hp roll
summon Skeleton_Squad --count 2 --hp roll
```

The exact flag syntax and available shortcuts will be established as the command system develops.

### 4. Command Processing and Responsibilities

Commands are an interface to the application, not the place where game rules are implemented.

The processing flow is:

**GM → Interface → Command Parser → Application → Domain → Persistence**

Each layer has a distinct responsibility:

- **Interface:** Receives user input and displays responses.
- **Command Parser:** Interprets the input, identifies the domain, operation, arguments, and options, and reports syntax errors.
- **Application:** Coordinates the requested operation and retrieves the necessary entities.
- **Domain:** Owns the entities, rules, validations, and actual state changes.
- **Persistence:** Stores and retrieves the resulting state.

For example, `actor damage Goblin_A 3` should not contain damage calculations inside the parser. The parser identifies the requested operation and its arguments; the application locates the actor; the domain validates and applies the damage.

This separation allows the same operations to be used by different interfaces without duplicating game logic.

### 5. Error Handling and Feedback

GRIMOIRE should provide clear, useful responses to commands.

Errors should identify what went wrong whenever possible:

- Entity not found.
- Invalid argument or operation.
- Insufficient resources.
- Invalid state transition.
- Missing or incompatible definition.
- Invalid command syntax.

A failed operation must not leave the Game in a partially modified state.

Operations should either complete successfully or leave the previous state unchanged. This is especially important for operations involving multiple entities, such as summoning a troop.

The interface should communicate successful changes as well as failures, allowing the GM to understand what happened without inspecting internal data.

### 6. Multiple Interfaces

The terminal will be the initial interface, but it should not dictate how the underlying application works.

A future menu-driven interface may provide navigation through entities, inventories, collections, rules, and other systems.

Both interfaces must use the same application operations and domain logic.

This means that adding a graphical or navigable interface later should not require rewriting the mechanics or data model.

The interface may eventually be switchable through a configurable keyboard shortcut, but this is not required for the initial version.

### 7. Reference and Documentation Commands

The `scroll` command provides access to the reference material stored in Collections.

Examples:

```text
scroll AC
scroll armor_class
scroll magic_windwall
```

The command should resolve known names and aliases to the corresponding reference entry.

Calling `scroll` without an argument may open an index of available material, allowing the GM to browse entries alphabetically or search for a subject.

Reference material explains rules and concepts; it does not execute them.

For example, `scroll AC` explains Armor Class, while the Mechanics system is responsible for calculating or applying rules that involve Armor Class.

This keeps documentation accessible during a session without mixing explanations with game operations.

## Future System: Audio and Environments

### 1. Audio Channels

GRIMOIRE will eventually include an audio management system designed to provide atmospheric sound during tabletop RPG sessions.

The system will initially provide four standard, independent playback channels:

| Channel | Purpose | Examples |
|---|---|---|
| BGM | Background music | Tavern music, battle themes, dungeon ambience |
| BGSFX 1 | Primary environmental ambience | Rain, storms, wind, forests, oceans |
| BGSFX 2 | Secondary environmental ambience | Conversations, crowds, campfires, machinery |
| SFX | Individual sound effects | Sword clashes, doors, footsteps, spell casting |

The two BGSFX channels allow the GM to combine environmental conditions with environmental activity.

For example, a tavern scene could use heavy rain on BGSFX 1 and people chatting on BGSFX 2. The same conversation recording could later be reused for a gathering around campfires.

Audio assets are independent of channels and can be assigned wherever appropriate.

The system should eventually allow additional channels if required.

### 2. Audio Assets and Playback

Audio files and their metadata belong to an Audio Collection.

Each channel maintains its own playback configuration, including:

- Assigned audio asset.
- Volume.
- Playback state.
- Looping behavior.
- Crossfade behavior when changing audio.

The system should support individual channel controls and a master volume.

Master volume affects the overall output without modifying individual channel volume settings.

### 3. Audio Commands

The `audio` command manages playback and channel configuration.

Examples:

```text
audio bgm play tavern_music
audio bgsfx1 play heavy_rain
audio bgsfx2 play pub_happy
audio sfx play door_open

audio bgm stop
audio stop bgm
audio stop all

audio bgm volume 70
audio master volume 85

audio bgm pause
audio bgm resume
```

Both `audio bgm stop` and `audio stop bgm` may be accepted as equivalent commands.

Stopping playback does not erase the channel's configuration.

The system should support looping and independent volume adjustments for each channel.

### 4. Crossfading and Transitions

Crossfading is enabled by default whenever a channel changes its assigned audio.

For example:

```text
audio bgm play tavern_music
```

If another track is already playing, GRIMOIRE smoothly transitions to the new track.

The GM may disable crossfading for an individual operation using the `nc` option:

```text
audio bgm play tavern_music nc
```

`nc` means *no crossfade*, causing the new audio to replace the previous one immediately.

Crossfade duration should eventually be configurable.

### 5. Audio Environments

An Environment is a reusable definition containing a complete audio configuration.

It stores:

- Audio asset assigned to each channel.
- Individual channel volumes.
- Master volume.
- Playback and looping settings.
- Other relevant playback configuration.

Environments belong to a dedicated Environment Collection and can be reused across Games.

Examples:

| Environment | BGM | BGSFX 1 | BGSFX 2 |
|---|---|---|---|
| `happy_pub_rain` | Tavern music | Heavy rain | Happy pub |
| `dangerous_mountain` | Suspense music | Strong wind | Distant thunder |
| `peaceful_camp` | Campfire music | Forest night | People chatting |
| `abandoned_castle` | Dark ambience | Wind | Creaking wood |

### 6. Environment Commands

The `env` command manages saved environments.

Examples:

```text
env save current happy_pub_rain
env play happy_pub_rain
env show happy_pub_rain
env list
env delete happy_pub_rain
```

`env save current` captures the current audio configuration and stores it as a reusable Environment definition.

`env play` loads the selected environment's configuration and applies it to the active channels.

Changing environments uses crossfading by default, allowing the different channels to transition smoothly.

### 7. Environment Independence and Cloning

Environment definitions remain independent of active Game configurations.

Playing an environment does not modify its original definition.

The GM may modify the active configuration and save it as a new environment.

In the future, environments may support cloning and variations.

For example, `dangerous_mountain_storm` could be created by cloning `dangerous_mountain` and changing its weather ambience.

This follows the same independent-cloning philosophy used throughout GRIMOIRE's Collections.

### 8. Separation of Responsibilities

The audio system distinguishes three concepts:

- **Audio Assets:** The actual sound files and their metadata.
- **Audio Channels:** Independent playback layers.
- **Audio Environments:** Reusable configurations combining audio assets and playback settings.

The active Game maintains its current audio configuration, while the reusable definitions remain stored in the Environment Collection.

The audio subsystem is a future feature and should be implemented after the core Game, Collections, and Persistence foundations are established.

## Mechanics and Rules

### 1. Design Philosophy

GRIMOIRE is a Dungeon Master's supporting tool, not an autonomous game manager or rules engine.

The GM remains responsible for interpreting and applying the rules of the RPG system being played.

GRIMOIRE focuses on bookkeeping, information retrieval, calculations directly related to stored values, and encounter organization.

It should help the GM manage a session without interrupting the flow of the game.

### 2. Character and Creature Information

GRIMOIRE stores relevant RPG information, including:

- Ability scores.
- Skills and proficiencies.
- Saving throws.
- Armor Class.
- Hit Points.
- Movement.
- Resistances and vulnerabilities.
- Conditions and status effects.
- Resources and abilities.

This information is primarily intended for quick retrieval and record keeping.

The GM can query an entity's information instead of interrupting players or relying on manually maintained notes.

GRIMOIRE does not independently determine whether an attack hits, whether a saving throw succeeds, or whether an action is permitted by the rules.

### 3. Dice and Rolls

Physical dice remain the primary method of rolling during sessions.

GRIMOIRE may provide optional dice simulation when the GM wants to make a secret roll without physically rolling behind the screen.

Dice simulation is a supporting feature, not a requirement for normal gameplay.

The GM remains responsible for deciding which dice to roll, interpreting the results, and applying the consequences.

### 4. Damage, Healing, and State Changes

GRIMOIRE records changes communicated by the GM.

Examples:

```text
player damage Balandir 4
player heal Balandir 6

actor damage Goblin_A 3
actor heal Goblin_A 2
```

The system updates the corresponding entity's state.

It does not independently calculate attack damage, determine critical hits, apply resistance rules, or decide whether healing is permitted.

The GM determines the result and communicates the change to GRIMOIRE.

### 5. Initiative and Encounter Management

Initiative management is a central feature of GRIMOIRE.

The GM records initiative rolls for participating actors. GRIMOIRE automatically sorts combatants by their recorded initiative values.

The encounter maintains an ordered list of participants and tracks the current turn.

Example:

```text
initiative start
initiative next
initiative next
initiative next
```

The `initiative next` operation advances to the next participant in the encounter.

The system should display the current participant and relevant turn information.

The GM must be able to modify initiative values, add or remove participants, and correct the order when necessary.

Rules for resolving initiative ties remain under the GM's control.

GRIMOIRE organizes the encounter; it does not dictate how combat must be conducted.

### 6. Rules and Reference Material

The Rules Collection stores reference material for the GM.

The `scroll` command retrieves and displays these entries, behaving similarly to a terminal command that reads a documentation file.

Entries may include:

- General RPG rules.
- Combat mechanics.
- Conditions and status effects.
- Equipment and items.
- Spells and abilities.
- Skills and saving throws.
- House rules and GM notes.

The reference system provides information but does not execute the rules it describes.

The GM consults the documentation and decides how to apply it during the session.

## Persistence and Data Integrity

### 1. File-Based Storage

GRIMOIRE will initially use a file-based persistence system.

JSON is the preferred storage format because it is human-readable, supports structured data, and integrates well with C++.

The implementation may use the `nlohmann/json` library.

Games and Collections are stored independently.

Each Game is an independent saved record that can be loaded, modified, and saved without affecting other Games.

Collections remain reusable libraries, independent of individual Game files.

The physical organization of files may evolve as the project grows.

### 2. Game Loading and Application State

GRIMOIRE distinguishes between the main application menu and an active Game.

When no Game is loaded, the application operates in its main menu.

The GM may create a new Game or load an existing one.

Loading a Game activates its state and makes Game-dependent commands available.

The `game load` operation switches to another Game, closing the currently active Game before loading the selected one.

The current Game must be saved before switching.

Commands that require an active Game should not be available when no Game is loaded.

### 3. Automatic Saving

GRIMOIRE automatically saves persistent changes after every successful state-changing operation.

The GM should not need to manually save after each command.

For example, when damage is applied to an actor, the operation updates the Game and saves the resulting state.

Failed operations must not modify persistent data.

A manual save command may still be provided as an additional convenience.

### 4. Safe File Writing

The persistence system should avoid directly overwriting the only valid copy of a Game file.

Instead, saving should follow a safer replacement process:

1. Serialize the updated state.
2. Write it to a temporary file.
3. Verify that the write completed successfully.
4. Replace the previous file with the new one using an atomic replacement operation.

This reduces the risk of losing an entire Game due to interruption during saving.

The system should report persistence failures clearly and avoid claiming that a change was saved when it was not.

### 5. Unique IDs and References

Every entity receives an internal unique identifier.

Display names are intended for human interaction, while internal IDs provide stable identity.

An entity can be renamed without changing its ID.

Relationships between entities should use internal IDs rather than display names whenever possible.

This prevents ambiguity when multiple entities share the same name.

Globally unique identifiers, such as UUIDs, are preferred.

### 6. Definitions and Instance Snapshots

When an entity is instantiated from a Collection definition, its relevant definition data is copied into the new instance.

The instance becomes independent of subsequent changes to its source definition.

For example, modifying the Goblin definition must not modify Goblin_A in an existing Game.

Instances may retain provenance information identifying their original definition and creation history.

Provenance records origin, not a live dependency.

This approach prioritizes independence and data integrity over minimizing duplicated information.

### 7. Backups and Recovery

GRIMOIRE should maintain automatic backups of Game files.

Backups may be created:

- When a Game is loaded.
- Periodically during active sessions.
- Before potentially destructive operations.

The number of retained backups should eventually be configurable.

The GM should be able to inspect available backups and restore an earlier Game state when necessary.

Backup and recovery operations must avoid silently overwriting the only available valid version.

### 8. Trash and Deletion

Deleted entities should initially be moved to a Trash collection rather than permanently removed.

Trash supports:

- Listing deleted entities.
- Restoring previously deleted entities.
- Permanently deleting individual entries.
- Emptying the Trash.

Trash must preserve sufficient information to restore an entity correctly.

Game instances, Collection definitions, and entire Games have different ownership and lifecycle rules, even though they may share the same general Trash philosophy.

### 9. Data Consistency and Atomic Operations

Operations that modify multiple entities or data structures must preserve consistency.

An operation should either complete successfully or leave the previous state unchanged.

For example, summoning a troop containing five actors should create all five actors or none of them.

The same principle applies to operations involving inventory transfers, resource consumption, crafting, and other multi-step changes.

Validation should occur before committing changes whenever possible.

The persistence system must not save partially completed operations as valid Game states.

### 10. Data Integrity and Versioning

Game and Collection files should contain format-version information.

This allows GRIMOIRE to identify files created by different application versions.

Future changes to the data model may require migration procedures to update older files without losing information.

The system should detect unreadable, incomplete, or incompatible files and provide useful recovery options rather than silently discarding their contents.