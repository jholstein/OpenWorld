# OpenWorld Multiplayer FPS Framework Documentation

## Overview

OpenWorld is a multiplayer first/third person shooter framework built for Unreal Engine. It features two key systems:

1. **Shards** - Distributed world hosting where different sections of the world are hosted on different servers
2. **Layering** - Automatic player distribution across layers to prevent performance issues

## Features

- Multiplayer networking with dedicated server support
- Shard-based world distribution
- Automatic layering for player density management
- Character movement with jumping
- Shooting mechanics with projectile system
- Melee attack system
- Player state management
- Load balancing across shards and layers

## Architecture

### Core Components

#### 1. Shard System

The shard system divides the game world into sections, each hosted on a separate server instance. Players can seamlessly transfer between shards.

**Key Classes:**
- `AOWShardManager` - Manages shards and shard transfers
- `FOWShard` - Defines a shard's region and properties
- `FOWLayer` - Represents a layer within a shard

**Shard Properties:**
- `ShardId` - Unique identifier
- `ShardName` - Human-readable name
- `RegionMin/RegionMax` - World bounds
- `CurrentLayer` - Current active layer
- `Players` - Players in this shard

#### 2. Layering System

When too many players are in one location, the system creates additional layers to distribute the network load.

**Key Classes:**
- `AOWLayerManager` - Manages layer creation and player distribution
- `FOWLayerState` - Current state of a layer
- `AOWPlayerController` - Links players to layers

**Layer Properties:**
- `LayerId` - Unique identifier within shard
- `PlayerCount` - Current players in layer
- `MaxPlayers` - Maximum capacity
- `Position` - Layer's spatial position

### Player System

#### 3. Character System

**AOWCharacter:**
- Movement with jumping
- Camera system (FPS/TPS)
- Shooting mechanics

**Key Functions:**
- `JumpAction()` - Initiates jump
- `Shoot()` - Fires weapon
- `MoveForward/MoveRight()` - Movement
- `LookUp/Turn()` - Camera control

#### 4. Weapon System

**AOWWeapon:**
- Fire rate control
- Ammo management
- Projectile spawning

**Key Functions:**
- `Fire()` - Single shot
- `StartFire()/StopFire()` - Auto-fire control
- `Reload()` - Reload weapon

#### 5. Projectile System

**AOWProjectile:**
- Movement physics
- Damage application
- Lifespan management

## Setup Instructions

### Prerequisites

- Unreal Engine 5.4+
- C++ development environment
- Git for version control

### Installation

1. Clone the repository:
   ```bash
   git clone <repository-url>
   cd OpenWorld
   ```

2. Generate project files:
   ```bash
   UnrealProjectGenerator OpenWorld.uproject
   ```

3. Open in Unreal Engine Editor

### Configuration

#### Shard Configuration

In the editor, add an `AOWShardManager` to your level:

1. Place the shard manager actor
2. Configure shard regions in the details panel:
   - Shard ID
   - Shard Name
   - Region bounds (Min/Max)
   - Layer settings

#### Layer Configuration

The layer manager automatically handles layer creation based on player count. Configure in defaults:

- `MaxLayersPerShard` - Maximum layers per shard
- `DefaultMaxPlayersPerLayer` - Players per layer
- `LayerSplitThreshold` - When to create new layer (0-1)
- `LayerMergeThreshold` - When to merge layers (0-1)

## Usage Guide

### Creating a Shard

1. Add `AOWShardManager` to level
2. Call `AddShard(ShardId, ShardName, Min, Max)` or configure in editor
3. Set shard boundaries in world space

### Creating Layers

Layers are created automatically, but you can manually create them:

```cpp
// In C++
ShardManager->AddLayer(ShardId, LayerId);
```

### Player Shard Transfer

```cpp
// Request shard transfer
PlayerController->RequestShardTransfer("1");

// Handle transfer events
// OnShardTransferComplete(String ShardId)
// OnShardTransferFailed(String ShardId)
```

### Player Layer Management

```cpp
// Get player's current layer
int32 Layer = PlayerController->GetLayerId();

// Move player to specific layer
// Handled automatically by shard manager
```

### Shooting

```cpp
// Start firing
Weapon->StartFire();

// Stop firing
Weapon->StopFire();

// Reload
Weapon->Reload();
```

## API Reference

### Shard Manager

#### Functions

- `AddShard(ShardId, ShardName, Min, Max)` - Add new shard
- `RemoveShard(ShardId)` - Remove shard
- `GetShard(ShardId)` - Get shard data
- `RequestShardTransfer(Player, NewShardId)` - Request transfer
- `CanTransferToShard(ShardId)` - Check if transfer is valid

#### Events

- `OnShardTransferComplete(NewShardId)` - Transfer succeeded
- `OnShardTransferFailed(ShardId)` - Transfer failed

### Layer Manager

#### Functions

- `CreateNewLayer(ShardId)` - Create new layer
- `DestroyLayer(ShardId, LayerId)` - Remove layer
- `AssignPlayerToLayer(Player, ShardId, LayerId)` - Assign player
- `MovePlayerBetweenLayers(Player, ShardId, SourceLayer, TargetLayer)` - Move player
- `GetActiveLayers(ShardId)` - Get all layers in shard
- `GetLayerState(ShardId, LayerId)` - Get layer info
- `GetLeastLoadedLayer(ShardId)` - Find least loaded layer
- `UpdateLayerManagement(ShardId)` - Update layer distribution

### Character

#### Movement

- `MoveForward(Value)` - Forward movement
- `MoveRight(Value)` - Right movement
- `JumpAction()` - Jump
- `StopJumping()` - Cancel jump

#### Camera

- `LookUp(Value)` - Look up/down
- `Turn(Value)` - Turn left/right

#### Combat

- `Shoot()` - Fire weapon
- `StartFire()` - Begin auto-fire
- `StopFire()` - Stop auto-fire

## Networking

### Replication

All key classes implement proper replication:

- `AOWPlayerController` - Shard/layer info
- `AOWShardManager` - Shard states
- `AOWLayerManager` - Layer states
- `AOWCharacter` - Position/rotation

### Server Authority

All shard and layer operations are server-authoritative. Clients request operations, server validates and executes.

### Latency Handling

- Client-side prediction for movement
- Server reconciliation
- Interpolation for visual smoothness

## Performance Optimization

### Shard Benefits

- Distributed network load
- Reduced bandwidth per server
- Scalable player capacity

### Layer Benefits

- Automatic load distribution
- Reduced collision detection load
- Optimized network updates per layer

### Best Practices

1. Keep shard sizes balanced
2. Monitor layer player counts
3. Use appropriate layer separation distances
4. Implement shard transfer cooldowns
5. Optimize network updates per layer

## Troubleshooting

### Common Issues

1. **Shard Transfer Fails**
   - Verify shard exists
   - Check network connectivity
   - Review server logs

2. **Layer Not Creating**
   - Check player count threshold
   - Verify layer manager is active
   - Review layer settings

3. **Performance Issues**
   - Increase layer separation
   - Reduce player count per layer
   - Optimize network replication rate

## Future Enhancements

- Dynamic shard creation based on player density
- Cross-shard player communication
- Layer-specific game modes
- Advanced load balancing algorithms
- Shard migration between servers

## License

MIT License - See LICENSE file for details.

## Support

For issues and questions:
- GitHub Issues
- Discord Community
- Documentation Portal
