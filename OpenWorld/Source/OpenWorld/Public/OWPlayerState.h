// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "OWPlayerState.generated.h"

UCLASS()
class OPENWORLD_API AOWPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AOWPlayerState();

protected:
	virtual void BeginPlay() override;

public:
	// Shard and layer
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Shards")
	FString GetShardId() const { return CurrentShardId; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Layers")
	int32 GetLayerId() const { return CurrentLayerId; }

	UFUNCTION(BlueprintCallable, Category = "Shards")
	void SetShardId(const FString& NewShardId);

	UFUNCTION(BlueprintCallable, Category = "Layers")
	void SetLayerId(int32 NewLayerId);

	// Player stats
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Stats")
	int32 GetKillCount() const { return KillCount; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Stats")
	int32 GetDeathCount() const { return DeathCount; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Stats")
	int32 GetScore() const { return Score; }

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddKill();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddDeath();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddScore(int32 Amount);

	// Player info
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "PlayerInfo")
	FString GetPlayerName() const { return PlayerName; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "PlayerInfo")
	FString GetPlayerId() const { return PlayerId; }

protected:
	// Shard and layer info
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Shards")
	FString CurrentShardId;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Layers")
	int32 CurrentLayerId;

	// Stats
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Stats")
	int32 KillCount;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Stats")
	int32 DeathCount;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Stats")
	int32 Score;

	// Player info
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "PlayerInfo")
	FString PlayerName;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "PlayerInfo")
	FString PlayerId;
};
