// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWShardManager.generated.h"

// Shard definition
USTRUCT(BlueprintType)
struct OPENWORLD_API FOWShard
{
	GENERATED_BODY()

public:
	FOWShard() : ShardId(0), HostServer(nullptr), CurrentLayer(0) {}

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	int32 ShardId;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	FString ShardName;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	FVector2D RegionMin;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	FVector2D RegionMax;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	int32 CurrentLayer;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	TArray<class AOWPlayerController*> Players;
};

// Layer definition
USTRUCT(BlueprintType)
struct OPENWORLD_API FOWLayer
{
	GENERATED_BODY()

public:
	FOWLayer() : LayerId(0), PlayerCount(0), MaxPlayers(100) {}

	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	int32 LayerId;

	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	int32 PlayerCount;

	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	int32 MaxPlayers;

	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	FVector Position;

	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	TArray<class AOWPlayerController*> Players;
};

// Player location info for layering
USTRUCT(BlueprintType)
struct OPENWORLD_API FOWPlayerLocationInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "PlayerLocation")
	FString PlayerId;

	UPROPERTY(BlueprintReadWrite, Category = "PlayerLocation")
	FVector Location;

	UPROPERTY(BlueprintReadWrite, Category = "PlayerLocation")
	int32 ShardId;

	UPROPERTY(BlueprintReadWrite, Category = "PlayerLocation")
	int32 LayerId;
};

UCLASS()
class OPENWORLD_API AOWShardManager : public AActor
{
	GENERATED_BODY()

public:
	AOWShardManager();

protected:
	virtual void BeginPlay() override;

public:
	// Shard management
	UFUNCTION(BlueprintCallable, Category = "Shards")
	void AddShard(int32 ShardId, const FString& ShardName, const FVector2D& Min, const FVector2D& Max);

	UFUNCTION(BlueprintCallable, Category = "Shards")
	void RemoveShard(int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Shards")
	FOWShard* GetShard(int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Shards")
	TArray<FOWShard> GetAllShards() const;

	UFUNCTION(BlueprintCallable, Category = "Shards")
	FVector2D GetShardRegionCenter(int32 ShardId);

	// Shard transfer
	UFUNCTION(BlueprintCallable, Category = "Shards")
	void RequestShardTransfer(class AOWPlayerController* Player, const FString& NewShardId);

	UFUNCTION(BlueprintCallable, Category = "Shards")
	bool CanTransferToShard(int32 ShardId);

	// Layer management
	UFUNCTION(BlueprintCallable, Category = "Layers")
	void AddLayer(int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	void RemoveLayer(int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	int32 GetLayerForPlayer(class AOWPlayerController* Player);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	int32 GetLayerForLocation(const FVector& Location, int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	TArray<int32> GetActiveLayers(int32 ShardId);

	// Player management
	UFUNCTION(BlueprintCallable, Category = "Players")
	void AddPlayerToShard(class AOWPlayerController* Player, int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Players")
	void RemovePlayerFromShard(class AOWPlayerController* Player, int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Players")
	void UpdatePlayerLocation(class AOWPlayerController* Player, const FVector& Location);

	UFUNCTION(BlueprintCallable, Category = "Players")
	TArray<AOWPlayerController*> GetPlayersInShard(int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Players")
	TArray<AOWPlayerController*> GetPlayersInLayer(int32 ShardId, int32 LayerId);

	// Player count
	UFUNCTION(BlueprintCallable, Category = "Players")
	int32 GetPlayerCount(int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Players")
	int32 GetLayerPlayerCount(int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Players")
	int32 GetTotalPlayerCount() const;

	// Check if layer needs to be created
	UFUNCTION(BlueprintCallable, Category = "Layers")
	bool ShouldCreateLayer(int32 ShardId, int32 MaxPlayersPerLayer);

protected:
	// Shards map
	UPROPERTY(Replicated)
	TMap<int32, FOWShard> Shards;

	// Layers map
	UPROPERTY(Replicated)
	TMap<int32, TMap<int32, FOWLayer>> Layers;

	// Player location tracking
	UPROPERTY(Replicated)
	TMap<FString, FOWPlayerLocationInfo> PlayerLocations;

	// Default layer max players
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Layering")
	int32 DefaultMaxPlayersPerLayer = 100;

	// Layer separation distance
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Layering")
	float LayerSeparationDistance = 1000.0f;

	// Shard activation threshold
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Shards")
	int32 ShardActivationThreshold = 50;
};
