// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWGameMode.h"
#include "OWShardManager.h"
#include "OWLayerManager.h"
#include "OWPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

AOWGameMode::AOWGameMode()
{
	ActivePlayerCount = 0;
	TotalShards = 0;
}

void AOWGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Spawn managers
	SpawnShardManager();
	SpawnLayerManager();
}

void AOWGameMode::SpawnShardManager()
{
	if (!ShardManager)
	{
		TArray<AOWShardManager*> ShardManagers;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AOWShardManager::StaticClass(), ShardManagers);

		if (ShardManagers.Num() > 0)
		{
			ShardManager = ShardManagers[0];
		}
		else
		{
			// Spawn new shard manager
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			ShardManager = GetWorld()->SpawnActor<AOWShardManager>(SpawnParams);
		}

		TotalShards = ShardManager ? ShardManager->GetAllShards().Num() : 1;
	}
}

void AOWGameMode::SpawnLayerManager()
{
	if (!LayerManager)
	{
		TArray<AOWLayerManager*> LayerManagers;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AOWLayerManager::StaticClass(), LayerManagers);

		if (LayerManagers.Num() > 0)
		{
			LayerManager = LayerManagers[0];
		}
		else
		{
			// Spawn new layer manager
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			LayerManager = GetWorld()->SpawnActor<AOWLayerManager>(SpawnParams);
		}
	}
}

void AOWGameMode::SpawnPlayerFromSpawnPoint(class APlayerController* PC, const FString& ShardId, int32 LayerId)
{
	if (!PC)
	{
		return;
	}

	// Find spawn point in shard
	FVector SpawnLocation = FVector::ZeroVector;
	FRotator SpawnRotation = FRotator::ZeroRotator;

	if (ShardManager)
	{
		FVector2D ShardCenter = ShardManager->GetShardRegionCenter(FCString::Atoi(*ShardId));
		SpawnLocation = FVector(ShardCenter.X, ShardCenter.Y, 0);
	}

	// Spawn player
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParams.Instigator = nullptr;

	AOWCharacter* Character = GetWorld()->SpawnActor<AOWCharacter>(SpawnLocation, SpawnRotation, SpawnParams);
	if (Character)
	{
		PC->Possess(Character);

		// Set shard and layer for player
		if (AOWPlayerController* PC_OW = Cast<AOWPlayerController>(PC))
		{
			PC_OW->SetShardId(ShardId);
			PC_OW->SetLayerId(LayerId);

			// Add player to shard
			if (ShardManager)
			{
				ShardManager->AddPlayerToShard(PC_OW, FCString::Atoi(*ShardId), LayerId);
			}
		}

		OnPlayerSpawned(PC);
	}
}

void AOWGameMode::OnPlayerConnected(class APlayerController* NewPlayer)
{
	if (NewPlayer)
	{
		ActivePlayerCount++;

		// Assign player to a shard and layer
		FString DefaultShard = TEXT("0");
		int32 DefaultLayer = 0;

		// Find least loaded layer
		if (LayerManager)
		{
			int32 LeastLoadedLayer = LayerManager->GetLeastLoadedLayer(0);
			if (LeastLoadedLayer >= 0)
			{
				DefaultLayer = LeastLoadedLayer;
			}
		}

		SpawnPlayerFromSpawnPoint(NewPlayer, DefaultShard, DefaultLayer);
	}
}

void AOWGameMode::OnPlayerDisconnected(class APlayerController* DisconnectedPlayer)
{
	if (DisconnectedPlayer)
	{
		ActivePlayerCount--;

		// Remove player from shard
		if (AOWPlayerController* PC_OW = Cast<AOWPlayerController>(DisconnectedPlayer))
		{
			if (ShardManager)
			{
				int32 ShardId = FCString::Atoi(*PC_OW->GetShardId());
				ShardManager->RemovePlayerFromShard(PC_OW, ShardId);
			}
		}
	}
}

void AOWGameMode::OnPlayerSpawned(class APlayerController* SpawnedPlayer)
{
	// Trigger event
	if (SpawnedPlayer)
	{
		// Could trigger Blueprint implementation
	}
}
