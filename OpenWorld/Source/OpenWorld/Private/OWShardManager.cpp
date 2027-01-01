// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWShardManager.h"
#include "OWPlayerController.h"
#include "OWLayerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

AOWShardManager::AOWShardManager()
{
	PrimaryActorTick.bCanEverTick = true;

	DefaultMaxPlayersPerLayer = 100;
	LayerSeparationDistance = 1000.0f;
	ShardActivationThreshold = 50;
}

void AOWShardManager::BeginPlay()
{
	Super::BeginPlay();

	// Initialize default shard if none exist
	if (Shards.Num() == 0)
	{
		AddShard(0, TEXT("Default"), FVector2D(-10000, -10000), FVector2D(10000, 10000));
	}
}

// Shard management
void AOWShardManager::AddShard(int32 ShardId, const FString& ShardName, const FVector2D& Min, const FVector2D& Max)
{
	FOWShard NewShard;
	NewShard.ShardId = ShardId;
	NewShard.ShardName = ShardName;
	NewShard.RegionMin = Min;
	NewShard.RegionMax = Max;
	NewShard.CurrentLayer = 0;

	Shards.Add(ShardId, NewShard);

	// Initialize layer 0 for this shard
	AddLayer(ShardId, 0);
}

void AOWShardManager::RemoveShard(int32 ShardId)
{
	if (Shards.Contains(ShardId))
	{
		Shards.Remove(ShardId);
	}
}

FOWShard* AOWShardManager::GetShard(int32 ShardId)
{
	if (Shards.Contains(ShardId))
	{
		return &Shards[ShardId];
	}
	return nullptr;
}

TArray<FOWShard> AOWShardManager::GetAllShards() const
{
	TArray<FOWShard> Result;
	for (const auto& Pair : Shards)
	{
		Result.Add(Pair.Value);
	}
	return Result;
}

FVector2D AOWShardManager::GetShardRegionCenter(int32 ShardId)
{
	if (Shards.Contains(ShardId))
	{
		const FOWShard& Shard = Shards[ShardId];
		return (Shard.RegionMin + Shard.RegionMax) / 2.0f;
	}
	return FVector2D::ZeroVector;
}

// Shard transfer
void AOWShardManager::RequestShardTransfer(class AOWPlayerController* Player, const FString& NewShardId)
{
	if (Player)
	{
		int32 TargetShardId = FCString::Atoi(*NewShardId);
		if (CanTransferToShard(TargetShardId))
		{
			// Remove from current shard
			if (Player->GetShardId() != TEXT(""))
			{
				int32 CurrentShard = FCString::Atoi(*Player->GetShardId());
				RemovePlayerFromShard(Player, CurrentShard);
			}

			// Add to new shard
			AddPlayerToShard(Player, TargetShardId, 0);

			// Update player shard ID
			Player->SetShardId(NewShardId);

			// Notify player
			Player->OnShardTransferComplete(NewShardId);
		}
		else
		{
			Player->OnShardTransferFailed(NewShardId);
		}
	}
}

bool AOWShardManager::CanTransferToShard(int32 ShardId)
{
	return Shards.Contains(ShardId);
}

// Layer management
void AOWShardManager::AddLayer(int32 ShardId, int32 LayerId)
{
	if (Shards.Contains(ShardId))
	{
		if (!Layers.Contains(ShardId))
		{
			Layers.Add(ShardId, TMap<int32, FOWLayer>());
		}

		FOWLayer NewLayer;
		NewLayer.LayerId = LayerId;
		NewLayer.PlayerCount = 0;
		NewLayer.MaxPlayers = DefaultMaxPlayersPerLayer;

		// Calculate layer position based on separation distance
		NewLayer.Position = FVector(0, LayerSeparationDistance * LayerId, 0);

		Layers[ShardId].Add(LayerId, NewLayer);
		Shards[ShardId].CurrentLayer = FMath::Max(Shards[ShardId].CurrentLayer, LayerId);
	}
}

void AOWShardManager::RemoveLayer(int32 ShardId, int32 LayerId)
{
	if (Layers.Contains(ShardId) && Layers[ShardId].Contains(LayerId))
	{
		Layers[ShardId].Remove(LayerId);
	}
}

int32 AOWShardManager::GetLayerForPlayer(class AOWPlayerController* Player)
{
	if (Player)
	{
		FString PlayerId = Player->GetPlayerId();
		if (PlayerLocations.Contains(PlayerId))
		{
			return PlayerLocations[PlayerId].LayerId;
		}
	}
	return 0;
}

int32 AOWShardManager::GetLayerForLocation(const FVector& Location, int32 ShardId)
{
	if (!Shards.Contains(ShardId))
	{
		return 0;
	}

	// Find which layer this location belongs to
	for (const auto& LayerPair : Layers[ShardId])
	{
		const FOWLayer& Layer = LayerPair.Value;
		if (FVector::Dist(Location, Layer.Position) < LayerSeparationDistance / 2.0f)
		{
			return Layer.LayerId;
		}
	}

	return 0;
}

TArray<int32> AOWShardManager::GetActiveLayers(int32 ShardId)
{
	TArray<int32> Result;
	if (Layers.Contains(ShardId))
	{
		for (const auto& Pair : Layers[ShardId])
		{
			Result.Add(Pair.Key);
		}
	}
	return Result;
}

// Player management
void AOWShardManager::AddPlayerToShard(class AOWPlayerController* Player, int32 ShardId, int32 LayerId)
{
	if (Player && Shards.Contains(ShardId))
	{
		// Update shard player list
		FOWShard& Shard = Shards[ShardId];
		FString PlayerId = Player->GetPlayerId();

		if (!Shard.Players.Contains(Player))
		{
			Shard.Players.Add(Player);
		}

		// Update layer player list
		if (Layers.Contains(ShardId) && Layers[ShardId].Contains(LayerId))
		{
			FOWLayer& Layer = Layers[ShardId][LayerId];
			if (!Layer.Players.Contains(Player))
			{
				Layer.Players.Add(Player);
				Layer.PlayerCount++;
			}
		}

		// Update player location info
		FOWPlayerLocationInfo Info;
		Info.PlayerId = PlayerId;
		Info.Location = Player->GetActorLocation();
		Info.ShardId = ShardId;
		Info.LayerId = LayerId;
		PlayerLocations.Add(PlayerId, Info);

		// Check if layer needs to be created
		if (ShouldCreateLayer(ShardId, DefaultMaxPlayersPerLayer))
		{
			int32 NewLayerId = Shard.CurrentLayer + 1;
			AddLayer(ShardId, NewLayerId);
		}
	}
}

void AOWShardManager::RemovePlayerFromShard(class AOWPlayerController* Player, int32 ShardId)
{
	if (Player && Shards.Contains(ShardId) && Layers.Contains(ShardId))
	{
		FString PlayerId = Player->GetPlayerId();
		FOWShard& Shard = Shards[ShardId];

		// Remove from shard players
		if (Shard.Players.Contains(Player))
		{
			Shard.Players.Remove(Player);
		}

		// Remove from all layers
		for (auto& LayerPair : Layers[ShardId])
		{
			FOWLayer& Layer = LayerPair.Value;
			if (Layer.Players.Contains(Player))
			{
				Layer.Players.Remove(Player);
				Layer.PlayerCount = FMath::Max(0, Layer.PlayerCount - 1);
			}
		}

		// Remove from player locations
		if (PlayerLocations.Contains(PlayerId))
		{
			PlayerLocations.Remove(PlayerId);
		}
	}
}

void AOWShardManager::UpdatePlayerLocation(class AOWPlayerController* Player, const FVector& Location)
{
	if (Player)
	{
		FString PlayerId = Player->GetPlayerId();
		if (PlayerLocations.Contains(PlayerId))
		{
			FOWPlayerLocationInfo& Info = PlayerLocations[PlayerId];
			Info.Location = Location;

			// Check if player moved to a different layer
			int32 NewLayerId = GetLayerForLocation(Location, Info.ShardId);
			if (NewLayerId != Info.LayerId)
			{
				// Remove from old layer
				if (Layers.Contains(Info.ShardId) && Layers[Info.ShardId].Contains(Info.LayerId))
				{
					FOWLayer& OldLayer = Layers[Info.ShardId][Info.LayerId];
					if (OldLayer.Players.Contains(Player))
					{
						OldLayer.Players.Remove(Player);
						OldLayer.PlayerCount = FMath::Max(0, OldLayer.PlayerCount - 1);
					}
				}

				// Add to new layer
				if (Layers.Contains(Info.ShardId) && Layers[Info.ShardId].Contains(NewLayerId))
				{
					FOWLayer& NewLayer = Layers[Info.ShardId][NewLayerId];
					if (!NewLayer.Players.Contains(Player))
					{
						NewLayer.Players.Add(Player);
						NewLayer.PlayerCount++;
					}
				}

				Info.LayerId = NewLayerId;
			}
		}
	}
}

TArray<AOWPlayerController*> AOWShardManager::GetPlayersInShard(int32 ShardId)
{
	if (Shards.Contains(ShardId))
	{
		return Shards[ShardId].Players;
	}
	return TArray<AOWPlayerController*>();
}

TArray<AOWPlayerController*> AOWShardManager::GetPlayersInLayer(int32 ShardId, int32 LayerId)
{
	TArray<AOWPlayerController*> Result;
	if (Layers.Contains(ShardId) && Layers[ShardId].Contains(LayerId))
	{
		return Layers[ShardId][LayerId].Players;
	}
	return Result;
}

int32 AOWShardManager::GetPlayerCount(int32 ShardId)
{
	if (Shards.Contains(ShardId))
	{
		return Shards[ShardId].Players.Num();
	}
	return 0;
}

int32 AOWShardManager::GetLayerPlayerCount(int32 ShardId, int32 LayerId)
{
	if (Layers.Contains(ShardId) && Layers[ShardId].Contains(LayerId))
	{
		return Layers[ShardId][LayerId].PlayerCount;
	}
	return 0;
}

int32 AOWShardManager::GetTotalPlayerCount() const
{
	int32 Total = 0;
	for (const auto& Pair : Shards)
	{
		Total += Pair.Value.Players.Num();
	}
	return Total;
}

bool AOWShardManager::ShouldCreateLayer(int32 ShardId, int32 MaxPlayersPerLayer)
{
	if (Shards.Contains(ShardId))
	{
		const FOWShard& Shard = Shards[ShardId];
		int32 CurrentPlayers = Shard.Players.Num();

		// Calculate number of layers needed
		int32 RequiredLayers = (CurrentPlayers + MaxPlayersPerLayer - 1) / MaxPlayersPerLayer;
		int32 ActiveLayers = Layers.Contains(ShardId) ? Layers[ShardId].Num() : 0;

		return RequiredLayers > ActiveLayers;
	}
	return false;
}
