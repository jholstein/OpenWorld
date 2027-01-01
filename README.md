# OpenWorld - Multiplayer FPS Framework

OpenWorld is a Unreal Engine C++ framework for multiplayer first/third person shooters with advanced distributed systems.

## Features

- **Multiplayer Networking** - Full server-authoritative networking with dedicated server support
- **Shard System** - Distributed world hosting where different sections are hosted on different servers
- **Layering System** - Automatic player distribution across layers to prevent performance issues
- **Character Movement** - Jumping, running, and camera control
- **Combat System** - Shooting with projectile physics
- **Melee Combat** - Melee attacks with configurable range and damage
- **Player Management** - Shard and layer tracking per player

## Architecture

### Shard System

The shard system divides the game world into sections, each hosted on separate server instances:

```
World -> Shard 0 (Server A) -> Layer 0, Layer 1, Layer 2
       Shard 1 (Server B) -> Layer 0, Layer 1
       Shard 2 (Server C) -> Layer 0
```

**Key Benefits:**
- Distributed network load across multiple servers
- Scales to large player counts
- Reduces latency per shard

### Layering System

When too many players are in one location, the system creates additional layers:

```
Shard 0
├─ Layer 0 (100 players) <- Full, creating new layer
├─ Layer 1 (50 players)   <- New layer created
└─ Layer 2 (50 players)   <- Another split
```

**Key Benefits:**
- Prevents performance degradation from too many players
- Automatic layer creation based on player count
- Optimized network updates per layer

## Project Structure

```
OpenWorld/
├── OpenWorld.uproject                    # Project configuration
├── OpenWorld/Source/OpenWorld/           # Main module source
│   ├── Public/                           # Header files
│   │   ├── OpenWorld.h                   # Module headers
│   │   ├── OWCharacter.h                 # Player character
│   │   ├── OWPlayerController.h          # Player controller
│   │   ├── OWPlayerState.h               # Player state
│   │   ├── OWShardManager.h              # Shard management
│   │   ├── OWLayerManager.h              # Layer management
│   │   ├── OWNetworkManager.h            # Network management
│   │   ├── OWWeapon.h                    # Weapon system
│   │   ├── OWProjectile.h                # Projectile system
│   │   └── OWUtils.h                     # Utility functions
│   └── Private/                          # Implementation files
├── OpenWorld/Content/                    # Game content
│   ├── Maps/                             # Level maps
│   │   └── OpenWorld/                    # Shard demo maps
│   ├── Blueprints/                       # Blueprint classes
│   │   ├── OpenWorld/                    # OpenWorld blueprints
│   │   │   ├── Characters/               # Character blueprints
│   │   │   ├── Networking/               # Network blueprints
│   │   │   ├── Shards/                   # Shard blueprints
│   │   │   └── Layers/                   # Layer blueprints
│   │   └── OpenWorldEditor/              # Editor blueprints
├── OpenWorld/Documentation/              # Documentation
│   └── OpenWorld_Framework_Documentation.md
└── OpenWorld/Source/OpenWorldEditor/     # Editor module
```

## Components

### Core Classes

#### AOWCharacter
Player character with movement, jumping, and shooting:
- Movement input handling
- Camera system (FPS/TPS)
- Jumping mechanics
- Weapon firing

#### AOWShardManager
Manages shards and shard transfers:
- Shard creation and management
- Player shard assignment
- Shard transfer logic
- Region management

#### AOWLayerManager
Handles layering system:
- Layer creation based on player count
- Player layer assignment
- Layer merging and splitting
- Load balancing

#### AOWPlayerController
Player controller with shard/layer tracking:
- Shard ID management
- Layer ID management
- Shard transfer requests
- Network player info

### Data Structures

#### FOWShard
```cpp
struct FOWShard
{
    int32 ShardId;
    FString ShardName;
    FVector2D RegionMin;
    FVector2D RegionMax;
    int32 CurrentLayer;
    TArray<AOWPlayerController*> Players;
};
```

#### FOWLayer
```cpp
struct FOWLayer
{
    int32 LayerId;
    int32 PlayerCount;
    int32 MaxPlayers;
    FVector Position;
    TArray<AOWPlayerController*> Players;
};
```

## Setup Instructions

### Prerequisites

- Unreal Engine 5.4 or later
- Visual Studio 2022 or Xcode 14+
- Git

### Building

1. Clone the repository:
```bash
git clone https://github.com/yourusername/OpenWorld.git
cd OpenWorld
```

2. Generate project files:
```bash
# Windows
GenerateProjectFiles.bat OpenWorld.uproject

# macOS
GenerateProjectFiles.sh OpenWorld.uproject
```

3. Open in Unreal Engine Editor:
```bash
# Windows
start OpenWorld.uproject

# macOS
open OpenWorld.uproject
```

### Configuration

#### Shard Configuration

1. Add `AOWShardManager` to your level
2. Configure shard regions:
   - Set `ShardId` and `ShardName`
   - Define `RegionMin` and `RegionMax`
   - Set layer thresholds

#### Layer Configuration

Configure layer settings in `AOWLayerManager`:
- `MaxLayersPerShard` - Maximum layers (default: 10)
- `DefaultMaxPlayersPerLayer` - Players per layer (default: 100)
- `LayerSplitThreshold` - Split at 80% capacity
- `LayerMergeThreshold` - Merge at 30% capacity

## Usage Guide

### Creating a Basic Level

1. Open or create a level in Unreal Engine Editor
2. Add `AOWShardManager` from the Actors panel
3. Add `AOWLayerManager` for layer management
4. Add `AOWGameMode` as the default game mode
5. Set default pawn to `AOWCharacter`
6. Configure spawn points

### Shard Transfer

To transfer a player to a different shard:

```cpp
// Request shard transfer
PlayerController->RequestShardTransfer("1");

// Handle events in Blueprint
// OnShardTransferComplete(String ShardId)
// OnShardTransferFailed(String ShardId)
```

### Layer Management

Layers are created automatically, but you can manually manage them:

```cpp
// Get player's current layer
int32 Layer = PlayerController->GetLayerId();

// Get layer state
FOWLayerState State = LayerManager->GetLayerState(ShardId, LayerId);

// Update layer management
LayerManager->UpdateLayerManagement(ShardId);
```

### Shooting

```cpp
// Start firing
Weapon->StartFire();

// Stop firing
Weapon->StopFire();

// Fire single shot
Weapon->Fire();

// Reload
Weapon->Reload();
```

## API Reference

### Shard Manager

| Function | Description |
|----------|-------------|
| `AddShard(ShardId, Name, Min, Max)` | Add new shard |
| `RemoveShard(ShardId)` | Remove shard |
| `RequestShardTransfer(Player, NewShardId)` | Request shard transfer |
| `CanTransferToShard(ShardId)` | Check if transfer valid |
| `GetPlayersInShard(ShardId)` | Get all players in shard |
| `GetPlayerCount(ShardId)` | Get player count |

### Layer Manager

| Function | Description |
|----------|-------------|
| `CreateNewLayer(ShardId)` | Create new layer |
| `DestroyLayer(ShardId, LayerId)` | Remove layer |
| `AssignPlayerToLayer(Player, ShardId, LayerId)` | Assign player to layer |
| `MovePlayerBetweenLayers(...)` | Move player between layers |
| `GetLeastLoadedLayer(ShardId)` | Find least loaded layer |
| `UpdateLayerManagement(ShardId)` | Update layer distribution |

### Player Controller

| Function | Description |
|----------|-------------|
| `RequestShardTransfer(NewShardId)` | Request shard transfer |
| `GetShardId()` | Get current shard ID |
| `SetShardId(NewShardId)` | Set shard ID |
| `GetLayerId()` | Get current layer ID |
| `SetLayerId(LayerId)` | Set layer ID |

## Networking

### Replication

All key classes implement proper replication:
- `AOWPlayerController` - Shard/layer info
- `AOWShardManager` - Shard states
- `AOWLayerManager` - Layer states
- `AOWCharacter` - Position/rotation

### Server Authority

All shard and layer operations are server-authoritative:
- Clients request operations
- Server validates and executes
- Results replicated to all clients

### Best Practices

1. Keep shard sizes balanced
2. Monitor layer player counts
3. Use appropriate layer separation distances
4. Implement shard transfer cooldowns
5. Optimize network update rates

## Demo

The `ShardDemo.umap` provides a demonstration of:
- Shard boundaries
- Layer separation
- Player transfer between shards
- Automatic layer creation

## Troubleshooting

### Common Issues

1. **Shard Transfer Fails**
   - Verify shard exists in shard manager
   - Check network connectivity
   - Review server logs

2. **Layer Not Creating**
   - Check player count threshold
   - Verify layer manager is active
   - Review layer settings

3. **Performance Issues**
   - Increase layer separation distance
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

## Contributing

Contributions are welcome! Please read our contributing guidelines before submitting PRs.

## Support

For issues and questions:
- Open an issue on GitHub
- Join our Discord community
- Check the documentation

## Credits

Created with Unreal Engine 5.4
