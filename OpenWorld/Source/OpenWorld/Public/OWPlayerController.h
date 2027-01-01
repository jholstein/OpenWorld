// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "OWPlayerController.generated.h"

UCLASS()
class OPENWORLD_API AOWPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AOWPlayerController();

	virtual void BeginPlay() override;

	// Shard functionality
	UFUNCTION(BlueprintCallable, Category = "Shards")
	void RequestShardTransfer(const FString& ShardId);

	UFUNCTION(BlueprintImplementableEvent, Category = "Shards")
	void OnShardTransferComplete(const FString& NewShardId);

	UFUNCTION(BlueprintImplementableEvent, Category = "Shards")
	void OnShardTransferFailed(const FString& ShardId);

	// Layer functionality
	UFUNCTION(BlueprintCallable, Category = "Layers")
	int32 GetLayerId() const { return CurrentLayerId; }

	UFUNCTION(BlueprintCallable, Category = "Layers")
	void SetLayerId(int32 LayerId);

	// Get shard ID
	UFUNCTION(BlueprintCallable, Category = "Shards")
	FString GetShardId() const { return CurrentShardId; }

	UFUNCTION(BlueprintCallable, Category = "Shards")
	void SetShardId(const FString& NewShardId);

protected:
	// Current shard ID
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Shards")
	FString CurrentShardId;

	// Current layer ID
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Layers")
	int32 CurrentLayerId;

	// Shard manager reference
	UPROPERTY()
	class AOWShardManager* ShardManager;
};
