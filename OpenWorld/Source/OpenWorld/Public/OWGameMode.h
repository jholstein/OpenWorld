// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OWGameMode.generated.h"

UCLASS()
class OPENWORLD_API AOWGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AOWGameMode();

protected:
	virtual void BeginPlay() override;

public:
	// Override spawning
	virtual void SpawnPlayerFromSpawnPoint(class APlayerController* PC, const FString& ShardId, int32 LayerId);

	// Shard management
	UFUNCTION(BlueprintCallable, Category = "Shards")
	void SpawnShardManager();

	UFUNCTION(BlueprintCallable, Category = "Shards")
	void SpawnLayerManager();

	// Player management
	UFUNCTION(BlueprintCallable, Category = "Players")
	void OnPlayerConnected(class APlayerController* NewPlayer);

	UFUNCTION(BlueprintCallable, Category = "Players")
	void OnPlayerDisconnected(class APlayerController* DisconnectedPlayer);

	UFUNCTION(BlueprintCallable, Category = "Players")
	void OnPlayerSpawned(class APlayerController* SpawnedPlayer);

	// Get shard manager
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Shards")
	class AOWShardManager* GetShardManager() const { return ShardManager; }

	// Get layer manager
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Layers")
	class AOWLayerManager* GetLayerManager() const { return LayerManager; }

protected:
	// Managers
	UPROPERTY()
	class AOWShardManager* ShardManager;

	UPROPERTY()
	class AOWLayerManager* LayerManager;

	// Player counts
	UPROPERTY(Replicated)
	int32 ActivePlayerCount;

	UPROPERTY(Replicated)
	int32 TotalShards;
};
