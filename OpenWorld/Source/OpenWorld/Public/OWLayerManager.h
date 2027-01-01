// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWLayerManager.generated.h"

// Layer state
USTRUCT(BlueprintType)
struct OPENWORLD_API FOWLayerState
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	int32 LayerId;

	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	int32 PlayerCount;

	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	int32 MaxPlayers;

	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	bool bIsFull;

	UPROPERTY(BlueprintReadWrite, Category = "Layer")
	TArray<FString> PlayerIds;
};

UCLASS()
class OPENWORLD_API AOWLayerManager : public AActor
{
	GENERATED_BODY()

public:
	AOWLayerManager();

protected:
	virtual void BeginPlay() override;

public:
	// Layer operations
	UFUNCTION(BlueprintCallable, Category = "Layers")
	int32 CreateNewLayer(int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	void DestroyLayer(int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	void MergeLayers(int32 ShardId, int32 SourceLayerId, int32 TargetLayerId);

	// Player operations
	UFUNCTION(BlueprintCallable, Category = "Layers")
	bool AssignPlayerToLayer(class AOWPlayerController* Player, int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	bool RemovePlayerFromLayer(class AOWPlayerController* Player, int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	bool MovePlayerBetweenLayers(class AOWPlayerController* Player, int32 ShardId, int32 SourceLayerId, int32 TargetLayerId);

	// Layer queries
	UFUNCTION(BlueprintCallable, Category = "Layers")
	TArray<int32> GetActiveLayers(int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	FOWLayerState GetLayerState(int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	TArray<FOWLayerState> GetAllLayerStates(int32 ShardId);

	// Load balancing
	UFUNCTION(BlueprintCallable, Category = "Layers")
	int32 GetLeastLoadedLayer(int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	int32 GetMostLoadedLayer(int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	float GetLayerLoadPercentage(int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	TArray<int32> GetOverloadedLayers(int32 ShardId, float ThresholdPercentage = 80.0f);

	// Auto layer management
	UFUNCTION(BlueprintCallable, Category = "Layers")
	void UpdateLayerManagement(int32 ShardId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	void AutoSplitLayer(int32 ShardId, int32 LayerId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	void AutoMergeLayers(int32 ShardId);

protected:
	// Shard layer storage
	UPROPERTY(Replicated)
	TMap<int32, TMap<int32, FOWLayerState>> ShardLayers;

	// Layer settings
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Layering")
	int32 MaxLayersPerShard = 10;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Layering")
	int32 DefaultMaxPlayersPerLayer = 100;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Layering")
	float LayerMergeThreshold = 0.3f; // Merge if below 30% capacity

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Layering")
	float LayerSplitThreshold = 0.8f; // Split if above 80% capacity

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Layering")
	float LayerMergeCooldown = 30.0f;

	UPROPERTY(Replicated)
	TMap<int32, float> LastLayerMergeTime;
};
