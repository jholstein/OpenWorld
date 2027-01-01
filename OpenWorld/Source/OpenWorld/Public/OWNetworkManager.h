// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWNetworkManager.generated.h"

USTRUCT(BlueprintType)
struct OPENWORLD_API FOWNetworkPlayerInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Player")
	FString PlayerId;

	UPROPERTY(BlueprintReadWrite, Category = "Player")
	FString PlayerName;

	UPROPERTY(BlueprintReadWrite, Category = "Player")
	int32 ShardId;

	UPROPERTY(BlueprintReadWrite, Category = "Player")
	int32 LayerId;

	UPROPERTY(BlueprintReadWrite, Category = "Player")
	FVector Location;

	UPROPERTY(BlueprintReadWrite, Category = "Player")
	FRotator Rotation;
};

USTRUCT(BlueprintType)
struct OPENWORLD_API FOWShardInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	int32 ShardId;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	FString ShardName;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	FVector2D MinBounds;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	FVector2D MaxBounds;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	int32 PlayerCount;

	UPROPERTY(BlueprintReadWrite, Category = "Shard")
	int32 LayerCount;
};

UCLASS()
class OPENWORLD_API AOWNetworkManager : public AActor
{
	GENERATED_BODY()

public:
	AOWNetworkManager();

protected:
	virtual void BeginPlay() override;

public:
	// Player info
	UFUNCTION(BlueprintCallable, Category = "Network")
	TArray<FOWNetworkPlayerInfo> GetAllPlayerInfo() const;

	UFUNCTION(BlueprintCallable, Category = "Network")
	FOWNetworkPlayerInfo GetPlayerInfo(const FString& PlayerId) const;

	UFUNCTION(BlueprintCallable, Category = "Network")
	TArray<FString> GetAllPlayerIds() const;

	// Shard info
	UFUNCTION(BlueprintCallable, Category = "Network")
	TArray<FOWShardInfo> GetAllShardInfo() const;

	UFUNCTION(BlueprintCallable, Category = "Network")
	FOWShardInfo GetShardInfo(int32 ShardId) const;

	// Connection status
	UFUNCTION(BlueprintCallable, Category = "Network")
	bool IsServer() const;

	UFUNCTION(BlueprintCallable, Category = "Network")
	bool IsClient() const;

	UFUNCTION(BlueprintCallable, Category = "Network")
	bool IsLocalPlayer(const FString& PlayerId) const;

	// Network statistics
	UFUNCTION(BlueprintCallable, Category = "Network")
	int32 GetTotalPlayers() const;

	UFUNCTION(BlueprintCallable, Category = "Network")
	int32 GetActiveShards() const;

	UFUNCTION(BlueprintCallable, Category = "Network")
	float GetNetworkLatency() const;

protected:
	// Player info map
	UPROPERTY(Replicated)
	TMap<FString, FOWNetworkPlayerInfo> PlayerInfoMap;

	// Shard info map
	UPROPERTY(Replicated)
	TMap<int32, FOWShardInfo> ShardInfoMap;

	// Network stats
	UPROPERTY(Replicated)
	float LastServerTickTime;

	UPROPERTY(Replicated)
	float TotalBytesSent;

	UPROPERTY(Replicated)
	float TotalBytesReceived;
};
