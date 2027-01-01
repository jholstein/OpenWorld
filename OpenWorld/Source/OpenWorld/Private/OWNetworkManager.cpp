// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWNetworkManager.h"
#include "OWShardManager.h"
#include "OWPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

AOWNetworkManager::AOWNetworkManager()
{
	PrimaryActorTick.bCanEverTick = true;

	LastServerTickTime = 0.0f;
	TotalBytesSent = 0.0f;
	TotalBytesReceived = 0.0f;
}

void AOWNetworkManager::BeginPlay()
{
	Super::BeginPlay();

	// Get shard manager
	TArray<AOWShardManager*> ShardManagers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AOWShardManager::StaticClass(), ShardManagers);

	if (ShardManagers.Num() > 0)
	{
		AOWShardManager* ShardManager = ShardManagers[0];

		// Populate shard info
		TArray<FOWShard> AllShards = ShardManager->GetAllShards();
		for (const FOWShard& Shard : AllShards)
		{
			FOWShardInfo Info;
			Info.ShardId = Shard.ShardId;
			Info.ShardName = Shard.ShardName;
			Info.MinBounds = Shard.RegionMin;
			Info.MaxBounds = Shard.RegionMax;
			Info.PlayerCount = Shard.Players.Num();
			Info.LayerCount = 1; // Simplified

			ShardInfoMap.Add(Shard.ShardId, Info);
		}
	}
}

// Player info
TArray<FOWNetworkPlayerInfo> AOWNetworkManager::GetAllPlayerInfo() const
{
	TArray<FOWNetworkPlayerInfo> Result;
	for (const auto& Pair : PlayerInfoMap)
	{
		Result.Add(Pair.Value);
	}
	return Result;
}

FOWNetworkPlayerInfo AOWNetworkManager::GetPlayerInfo(const FString& PlayerId) const
{
	if (PlayerInfoMap.Contains(PlayerId))
	{
		return PlayerInfoMap[PlayerId];
	}
	return FOWNetworkPlayerInfo();
}

TArray<FString> AOWNetworkManager::GetAllPlayerIds() const
{
	TArray<FString> Result;
	for (const auto& Pair : PlayerInfoMap)
	{
		Result.Add(Pair.Key);
	}
	return Result;
}

// Shard info
TArray<FOWShardInfo> AOWNetworkManager::GetAllShardInfo() const
{
	TArray<FOWShardInfo> Result;
	for (const auto& Pair : ShardInfoMap)
	{
		Result.Add(Pair.Value);
	}
	return Result;
}

FOWShardInfo AOWNetworkManager::GetShardInfo(int32 ShardId) const
{
	if (ShardInfoMap.Contains(ShardId))
	{
		return ShardInfoMap[ShardId];
	}
	return FOWShardInfo();
}

// Connection status
bool AOWNetworkManager::IsServer() const
{
	return GetWorld()->IsServer();
}

bool AOWNetworkManager::IsClient() const
{
	return GetWorld()->IsClient() && !IsServer();
}

bool AOWNetworkManager::IsLocalPlayer(const FString& PlayerId) const
{
	// Check if this player is controlled by a local controller
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AOWPlayerController* PC = Cast<AOWPlayerController>(It->Get());
		if (PC && PC->GetPlayerId() == PlayerId)
		{
			return PC->IsLocalController();
		}
	}
	return false;
}

// Network statistics
int32 AOWNetworkManager::GetTotalPlayers() const
{
	return PlayerInfoMap.Num();
}

int32 AOWNetworkManager::GetActiveShards() const
{
	return ShardInfoMap.Num();
}

float AOWNetworkManager::GetNetworkLatency() const
{
	if (GetWorld()->GetNetMode() < NM_Client)
	{
		return 0.0f;
	}

	// Get average latency from all players
	float TotalLatency = 0.0f;
	int32 PlayerCount = 0;

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		if (PC && PC->HasNetOwner())
		{
			TotalLatency += PC->GetLastLatency();
			PlayerCount++;
		}
	}

	return PlayerCount > 0 ? TotalLatency / PlayerCount : 0.0f;
}
