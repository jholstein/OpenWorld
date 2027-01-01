// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWPlayerState.h"
#include "OWShardManager.h"
#include "OWLayerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

AOWPlayerState::AOWPlayerState()
{
	KillCount = 0;
	DeathCount = 0;
	Score = 0;
	CurrentShardId = TEXT("0");
	CurrentLayerId = 0;
}

void AOWPlayerState::BeginPlay()
{
	Super::BeginPlay();

	// Set player info
	if (PlayerName.IsEmpty())
	{
		PlayerName = TEXT("Player") + FString::FromInt(FMath::RandRange(1000, 9999));
	}

	if (PlayerId.IsEmpty())
	{
		PlayerId = TEXT("Player") + FString::FromInt(FMath::RandRange(100000, 999999));
	}
}

void AOWPlayerState::SetShardId(const FString& NewShardId)
{
	CurrentShardId = NewShardId;
}

void AOWPlayerState::SetLayerId(int32 NewLayerId)
{
	CurrentLayerId = NewLayerId;
}

void AOWPlayerState::AddKill()
{
	KillCount++;
	Score += 100;
}

void AOWPlayerState::AddDeath()
{
	DeathCount++;
}

void AOWPlayerState::AddScore(int32 Amount)
{
	Score += Amount;
}
