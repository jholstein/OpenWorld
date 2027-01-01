# OpenWorld Source Code Structure

## Module Structure

### OpenWorld (Runtime Module)

Main module containing all game logic.

#### Public Headers

- `OpenWorld.h` - Main module header
- `OWCharacter.h` - Player character with movement/shooting
- `OWPlayerController.h` - Player controller with shard/layer tracking
- `OWPlayerState.h` - Player state management
- `OWShardManager.h` - Shard management system
- `OWLayerManager.h` - Layering system management
- `OWNetworkManager.h` - Network management
- `OWWeapon.h` - Weapon system
- `OWProjectile.h` - Projectile physics
- `OWGameMode.h` - Game mode implementation
- `OWUtils.h` - Utility functions

#### Private Implementations

- `OpenWorld.cpp` - Module implementation
- `OWCharacter.cpp` - Character implementation
- `OWPlayerController.cpp` - Player controller implementation
- `OWPlayerState.cpp` - Player state implementation
- `OWShardManager.cpp` - Shard manager implementation
- `OWLayerManager.cpp` - Layer manager implementation
- `OWNetworkManager.cpp` - Network manager implementation
- `OWWeapon.cpp` - Weapon implementation
- `OWProjectile.cpp` - Projectile implementation
- `OWGameMode.cpp` - Game mode implementation
- `OWUtils.cpp` - Utility functions

### OpenWorldEditor (Editor Module)

Editor-specific functionality for the framework.

## Build Configuration

### Build Files

- `OpenWorld.Build.cs` - Runtime module build configuration
- `OpenWorldEditor.Build.cs` - Editor module build configuration

### Project Files

- `OpenWorld.uproject` - Project configuration

## Dependencies

### Engine Modules

- Core
- CoreUObject
- Engine
- InputCore
- GameplayTags
- GameplayTasks
- NetworkMessage
- SignificanceManager

## Architecture

### Shard System

The shard system divides the game world into sections, each hosted on separate server instances:

```
World -> Shard 0 (Server A) -> Layer 0, Layer 1, Layer 2
       Shard 1 (Server B) -> Layer 0, Layer 1
       Shard 2 (Server C) -> Layer 0
```

### Layering System

When too many players are in one location, the system creates additional layers:

```
Shard 0
├─ Layer 0 (100 players) <- Full, creating new layer
├─ Layer 1 (50 players)   <- New layer created
└─ Layer 2 (50 players)   <- Another split
```

## Key Classes

### AOWCharacter
Player character with:
- Movement with jumping
- Camera system (FPS/TPS)
- Shooting mechanics

### AOWShardManager
Manages shards:
- Shard creation and management
- Player shard assignment
- Shard transfer logic
- Region management

### AOWLayerManager
Handles layering:
- Layer creation based on player count
- Player layer assignment
- Layer merging and splitting
- Load balancing

### AOWPlayerController
Player controller with:
- Shard ID management
- Layer ID management
- Shard transfer requests
- Network player info

## Usage

### Creating a New Class

1. Add header to `Public/` directory
2. Add implementation to `Private/` directory
3. Update build file if needed
4. Include header in module's PCH

### Adding New Features

1. Create new header in `Public/`
2. Implement in `Private/`
3. Add to build file if needed
4. Document the feature

## Build Instructions

### Windows

1. Generate project files:
   ```bash
   GenerateProjectFiles.bat OpenWorld.uproject
   ```

2. Build in Visual Studio

### macOS

1. Generate project files:
   ```bash
   GenerateProjectFiles.sh OpenWorld.uproject
   ```

2. Build in Xcode

## Code Style

- Follow Unreal Engine code style
- Use camelCase for functions
- Use F prefix for structs
- Use A prefix for Actors
- Use U prefix for UObjects

## License

MIT License
