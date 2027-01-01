// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWLayerManager.h"
#include "OWShardManager.h"
#include "OWPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

AOWLayerManager::AOWLayerManager()
{
	PrimaryActorTick.bCanEverTick = true;

	MaxLayersPerShard = 10;
	DefaultMaxPlayersPerLayer = 100;
	LayerMergeThreshold = 0.3f;
	LayerSplitThreshold = 0.8f;
	LayerMergeCooldown = 30.0f;
}

void AOWLayerManager::BeginPlay()
{
	Super::BeginPlay();

	// Initialize layers for all shards
	TArray<AOWShardManager*> ShardManagers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AOWShardManager::StaticClass(), ShardManagers);

	if (ShardManagers.Num() > 0)
	{
		AOWShardManager* ShardManager = ShardManagers[0];
		TArray<FOWShard> AllShards = ShardManager->GetAllShards();

		for (const FOWShard& Shard : AllShards)
		{
			// Create initial layer for each shard
			FOWLayerState InitialLayer;
			InitialLayer.LayerId = 0;
			InitialLayer.PlayerCount = 0;
			InitialLayer.MaxPlayers = DefaultMaxPlayersPerLayer;
			InitialLayer.bIsFull = false;

			ShardLayers.Add(Shard.ShardId, TMap<int32, FOWLayerState>());
			ShardLayers[Shard.ShardId].Add(0, InitialLayer);
		}
	}
}

// Layer operations
int32 AOWLayerManager::CreateNewLayer(int32 ShardId)
{
	if (!ShardLayers.Contains(ShardId))
	{
		return -1;
	}

	int32 NewLayerId = ShardLayers[ShardId].Num();
	if (NewLayerId >= MaxLayersPerShard)
	{
		return -1;
	}

	FOWLayerState NewLayer;
	NewLayer.LayerId = NewLayerId;
	NewLayer.PlayerCount = 0;
	NewLayer.MaxPlayers = DefaultMaxPlayersPerLayer;
	NewLayer.bIsFull = false;

	ShardLayers[ShardId].Add(NewLayerId, NewLayer);

	return NewLayerId;
}

void AOWLayerManager::DestroyLayer(int32 ShardId, int32 LayerId)
{
	if (ShardLayers.Contains(ShardId) && ShardLayers[ShardId].Contains(LayerId))
	{
		// Move players to layer 0 if this isn't layer 0
		if (LayerId > 0)
		{
			FOWLayerState& Layer = ShardLayers[ShardId][LayerId];
			for (const FString& PlayerId : Layer.PlayerIds)
			{
				// Move player to layer 0
				if (ShardLayers[ShardId].Contains(0))
				{
					FOWLayerState& TargetLayer = ShardLayers[ShardId][0];
					TargetLayer.PlayerIds.Add(PlayerId);
					TargetLayer.PlayerCount++;
				}
			}
		}

		ShardLayers[ShardId].Remove(LayerId);
	}
}

void AOWLayerManager::MergeLayers(int32 ShardId, int32 SourceLayerId, int32 TargetLayerId)
{
	if (!ShardLayers.Contains(ShardId) || !ShardLayers[ShardId].Contains(SourceLayerId) || !ShardLayers[ShardId].Contains(TargetLayerId))
	{
		return;
	}

	FOWLayerState& SourceLayer = ShardLayers[ShardId][SourceLayerId];
	FOWLayerState& TargetLayer = ShardLayers[ShardId][TargetLayerId];

	// Move all players from source to target
	for (const FString& PlayerId : SourceLayer.PlayerIds)
	{
		TargetLayer.PlayerIds.Add(PlayerId);
		TargetLayer.PlayerCount++;
	}

	SourceLayer.PlayerIds.Empty();
	SourceLayer.PlayerCount = 0;
	SourceLayer.bIsFull = false;

	// Update merge time
	LastLayerMergeTime.Add(ShardId, GetWorld()->TimeSeconds);
}

// Player operations
bool AOWLayerManager::AssignPlayerToLayer(class AOWPlayerController* Player, int32 ShardId, int32 LayerId)
{
	if (!Player || !ShardLayers.Contains(ShardId) || !ShardLayers[ShardId].Contains(LayerId))
	{
		return false;
	}

	FString PlayerId = Player->GetPlayerId();
	FOWLayerState& Layer = ShardLayers[ShardId][LayerId];

	if (Layer.PlayerIds.Contains(PlayerId))
	{
		return true; // Already in layer
	}

	if (Layer.PlayerCount >= Layer.MaxPlayers)
	{
		Layer.bIsFull = true;
		return false; // Layer is full
	}

	Layer.PlayerIds.Add(PlayerId);
	Layer.PlayerCount++;
	Layer.bIsFull = (Layer.PlayerCount >= Layer.MaxPlayers);

	return true;
}

bool AOWLayerManager::RemovePlayerFromLayer(class AOWPlayerController* Player, int32 ShardId, int32 LayerId)
{
	if (!Player || !ShardLayers.Contains(ShardId) || !ShardLayers[ShardId].Contains(LayerId))
	{
		return false;
	}

	FString PlayerId = Player->GetPlayerId();
	FOWLayerState& Layer = ShardLayers[ShardId][LayerId];

	if (!Layer.PlayerIds.Contains(PlayerId))
	{
		return false; // Player not in layer
	}

	Layer.PlayerIds.Remove(PlayerId);
	Layer.PlayerCount = FMath::Max(0, Layer.PlayerCount - 1);
	Layer.bIsFull = false;

	return true;
}

bool AOWLayerManager::MovePlayerBetweenLayers(class AOWPlayerController* Player, int32 ShardId, int32 SourceLayerId, int32 TargetLayerId)
{
	if (!RemovePlayerFromLayer(Player, ShardId, SourceLayerId))
	{
		return false;
	}

	return AssignPlayerToLayer(Player, ShardId, TargetLayerId);
}

// Layer queries
TArray<int32> AOWLayerManager::GetActiveLayers(int32 ShardId)
{
	TArray<int32> Result;
	if (ShardLayers.Contains(ShardId))
	{
		for (const auto& Pair : ShardLayers[ShardId])
		{
			Result.Add(Pair.Key);
		}
	}
	return Result;
}

FOWLayerState AOWLayerManager::GetLayerState(int32 ShardId, int32 LayerId)
{
	if (ShardLayers.Contains(ShardId) && ShardLayers[ShardId].Contains(LayerId))
	{
		return ShardLayers[ShardId][LayerId];
	}
	return FOWLayerState();
}

TArray<FOWLayerState> AOWLayerManager::GetAllLayerStates(int32 ShardId)
{
	TArray<FOWLayerState> Result;
	if (ShardLayers.Contains(ShardId))
	{
		for (const auto& Pair : ShardLayers[ShardId])
		{
			Result.Add(Pair.Value);
		}
	}
	return Result;
}

// Load balancing
int32 AOWLayerManager::GetLeastLoadedLayer(int32 ShardId)
{
	if (!ShardLayers.Contains(ShardId) || ShardLayers[ShardId].Num() == 0)
	{
		return -1;
	}

	int32 LeastLoadedLayer = -1;
	int32 MinPlayers = MAX_int32;

	for (const auto& Pair : ShardLayers[ShardId])
	{
		if (Pair.Value.PlayerCount < MinPlayers)
		{
			MinPlayers = Pair.Value.PlayerCount;
			LeastLoadedLayer = Pair.Key;
		}
	}

	return LeastLoadedLayer;
}

int32 AOWLayerManager::GetMostLoadedLayer(int32 ShardId)
{
	if (!ShardLayers.Contains(ShardId) || ShardLayers[ShardId].Num() == 0)
	{
		return -1;
	}

	int32 MostLoadedLayer = -1;
	int32 MaxPlayers = -1;

	for (const auto& Pair : ShardLayers[ShardId])
	{
		if (Pair.Value.PlayerCount > MaxPlayers)
		{
			MaxPlayers = Pair.Value.PlayerCount;
			MostLoadedLayer = Pair.Key;
		}
	}

	return MostLoadedLayer;
}

float AOWLayerManager::GetLayerLoadPercentage(int32 ShardId, int32 LayerId)
{
	if (!ShardLayers.Contains(ShardId) || !ShardLayers[ShardId].Contains(LayerId))
	{
		return 0.0f;
	}

	const FOWLayerState& Layer = ShardLayers[ShardId][LayerId];
	return (Layer.PlayerCount / (float)Layer.MaxPlayers) * 100.0f;
}

TArray<int32> AOWLayerManager::GetOverloadedLayers(int32 ShardId, float ThresholdPercentage)
{
	TArray<int32> Result;
	if (!ShardLayers.Contains(ShardId))
	{
		return Result;
	}

	for (const auto& Pair : ShardLayers[ShardId])
	{
		float Load = GetLayerLoadPercentage(ShardId, Pair.Key);
		if (Load >= ThresholdPercentage)
		{
			Result.Add(Pair.Key);
		}
	}

	return Result;
}

// Auto layer management
void AOWLayerManager::UpdateLayerManagement(int32 ShardId)
{
	TArray<int32> OverloadedLayers = GetOverloadedLayers(ShardId, LayerSplitThreshold * 100.0f);
	TArray<int32> UnderloadedLayers;

	for (const auto& Pair : ShardLayers[ShardId])
	{
		float Load = GetLayerLoadPercentage(ShardId, Pair.Key);
		if (Load <= LayerMergeThreshold * 100.0f && Pair.Key > 0)
		{
			UnderloadedLayers.Add(Pair.Key);
		}
	}

	// Split overloaded layers
	for (int32 LayerId : OverloadedLayers)
	{
		if (ShardLayers[ShardId].Num() < MaxLayersPerShard)
		{
			int32 NewLayerId = CreateNewLayer(ShardId);
			if (NewLayerId > 0)
			{
				AutoSplitLayer(ShardId, LayerId);
			}
		}
	}

	// Merge underloaded layers
	float CurrentTime = GetWorld()->TimeSeconds;
	for (int32 LayerId : UnderloadedLayers)
	{
		if (LastLayerMergeTime.Contains(ShardId))
		{
			float TimeSinceMerge = CurrentTime - LastLayerMergeTime[ShardId];
			if (TimeSinceMerge > LayerMergeCooldown)
			{
				int32 TargetLayer = GetLeastLoadedLayer(ShardId);
				if (TargetLayer >= 0 && TargetLayer != LayerId)
				{
					MergeLayers(ShardId, LayerId, TargetLayer);
				}
			}
		}
	}
}

void AOWLayerManager::AutoSplitLayer(int32 ShardId, int32 LayerId)
{
	if (!ShardLayers.Contains(ShardId) || !ShardLayers[ShardId].Contains(LayerId))
	{
		return;
	}

	FOWLayerState& Layer = ShardLayers[ShardId][LayerId];
	int32 NewLayerId = Layer.LayerId + 1;

	// Split players in half
	int32 SplitIndex = Layer.PlayerIds.Num() / 2;
	TArray<FString> NewLayerPlayers;

	for (int32 i = 0; i < SplitIndex; i++)
	{
		FString PlayerId = Layer.PlayerIds[i];
		NewLayerPlayers.Add(PlayerId);
	}

	// Remove moved players from old layer
	for (int32 i = 0; i < SplitIndex; i++)
	{
		Layer.PlayerIds.RemoveAt(0);
		Layer.PlayerCount--;
	}

	// Create new layer if needed
	if (!ShardLayers[ShardId].Contains(NewLayerId))
	{
		CreateNewLayer(ShardId);
	}

	// Add players to new layer
	FOWLayerState& NewLayer = ShardLayers[ShardId][NewLayerId];
	for (const FString& PlayerId : NewLayerPlayers)
	{
		NewLayer.PlayerIds.Add(PlayerId);
		NewLayer.PlayerCount++;
	}
}

void AOWLayerManager::AutoMergeLayers(int32 ShardId)
{
	TArray<int32> LayersToMerge;

	for (const auto& Pair : ShardLayers[ShardId])
	{
		float Load = GetLayerLoadPercentage(ShardId, Pair.Key);
		if (Load <= LayerMergeThreshold * 100.0f && Pair.Key > 0)
		{
			LayersToMerge.Add(Pair.Key);
		}
	}

	if (LayersToMerge.Num() > 1)
	{
		int32 TargetLayer = GetLeastLoadedLayer(ShardId);
		for (int32 LayerId : LayersToMerge)
		{
			if (LayerId != TargetLayer)
			{
				MergeLayers(ShardId, LayerId, TargetLayer);
			}
		}
	}
}
