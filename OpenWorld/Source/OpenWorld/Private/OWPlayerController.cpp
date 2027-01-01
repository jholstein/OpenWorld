// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWPlayerController.h"
#include "OWShardManager.h"

AOWPlayerController::AOWPlayerController()
{
	CurrentShardId = TEXT("Default");
	CurrentLayerId = 0;
	ShardManager = nullptr;
}

void AOWPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Find shard manager in world
	TArray<AOWShardManager*> ShardManagers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AOWShardManager::StaticClass(), ShardManagers);
	if (ShardManagers.Num() > 0)
	{
		ShardManager = ShardManagers[0];
	}
}

void AOWPlayerController::RequestShardTransfer(const FString& ShardId)
{
	if (ShardManager)
	{
		ShardManager->RequestShardTransfer(this, ShardId);
	}
}

void AOWPlayerController::SetLayerId(int32 LayerId)
{
	CurrentLayerId = LayerId;
}

void AOWPlayerController::SetShardId(const FString& NewShardId)
{
	if (CurrentShardId != NewShardId)
	{
		CurrentShardId = NewShardId;
		OnShardTransferComplete(NewShardId);
	}
}
