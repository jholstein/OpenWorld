# OpenWorld Quick Start Guide

## Overview

OpenWorld is a Unreal Engine C++ framework for multiplayer FPS games with shard-based world distribution and automatic layering for player management.

## Prerequisites

- Unreal Engine 5.4 or later
- Visual Studio 2022 or Xcode 14+
- Git

## Installation

1. Clone the repository:
```bash
git clone https://github.com/yourusername/OpenWorld.git
cd OpenWorld
```

2. Open the project:
```bash
# Windows
start OpenWorld.uproject

# macOS
open OpenWorld.uproject
```

3. Build the project in Visual Studio/Xcode

## Core Systems

### Shard System

Distributes world across multiple servers:
- Each shard hosts a section of the world
- Players can transfer between shards
- Reduces network load per server

### Layering System

Manages player density:
- Automatic layer creation when player count exceeds threshold
- Layers separate players to prevent performance issues
- Configurable layer sizes

## Quick Start

1. Add `AOWShardManager` to your level
2. Add `AOWLayerManager` for layer management
3. Set `AOWGameMode` as default
4. Set default pawn to `AOWCharacter`
5. Configure shard regions and layer settings

## Example: Shard Transfer

```cpp
// Request shard transfer
PlayerController->RequestShardTransfer("1");

// Handle transfer events in Blueprint
OnShardTransferComplete(String ShardId)
```

## Example: Layer Management

```cpp
// Get player's layer
int32 Layer = PlayerController->GetLayerId();

// Update layer management
LayerManager->UpdateLayerManagement(ShardId);
```

## API Reference

### AOWCharacter
- `JumpAction()` - Jump
- `Shoot()` - Fire weapon
- `StartFire()/StopFire()` - Auto-fire control
- `MeleeAttack()` - Melee attack
- `StartMeleeAttack()/StopMeleeAttack()` - Melee attack control

### AOWShardManager
- `AddShard(ShardId, Name, Min, Max)` - Add shard
- `RequestShardTransfer(Player, NewShardId)` - Transfer player
- `GetPlayerCount(ShardId)` - Get player count

### AOWLayerManager
- `CreateNewLayer(ShardId)` - Create layer
- `AssignPlayerToLayer(...)` - Assign player
- `GetLeastLoadedLayer(ShardId)` - Find least loaded layer

## Next Steps

1. Read the full documentation
2. Review the example maps
3. Customize for your game
4. Deploy with multiple servers

## Support

- Documentation: `OpenWorld/Documentation/`
- GitHub Issues: Bug reports
- Discord: Community support
