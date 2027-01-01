// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "OWSkill.h"
#include "OWPlayerState.generated.h"

UCLASS()
class OPENWORLD_API AOWPlayerState : public APlayerState, public IOWSkillInterface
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

	// Skill interface implementation
	UFUNCTION(BlueprintCallable, Category = "Skills")
	virtual void AddSkillXP(EOWSkillType SkillType, float XP);

	UFUNCTION(BlueprintCallable, Category = "Skills")
	virtual void PerformAction(EOWActionType ActionType);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Skills")
	virtual int32 GetSkillLevel(EOWSkillType SkillType) const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Skills")
	virtual TMap<EOWSkillType, FOWSkillData> GetSkillData() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Skills")
	virtual int32 CalculateHitpoints() const;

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

	// Skill data
	UPROPERTY(ReplicatedUsing = OnRep_SkillData)
	TMap<EOWSkillType, FOWSkillData> SkillData;

	UFUNCTION()
	virtual void OnRep_SkillData();
};
