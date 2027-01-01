// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWSkillManager.h"
#include "OWPlayerState.h"
#include "Net/UnrealNetwork.h"

AOWSkillManager::AOWSkillManager()
{
	PrimaryActorTick.bCanEverTick = true;

	// Initialize database info
	DatabaseInfo.ShardId = TEXT("0");
	DatabaseInfo.DatabaseHost = TEXT("localhost");
	DatabaseInfo.DatabasePort = 5432;
	DatabaseInfo.DatabaseName = TEXT("openworld");
	DatabaseInfo.DatabaseUser = TEXT("postgres");
	DatabaseInfo.DatabasePassword = TEXT("");

	// Initialize skill data
	for (int32 i = 0; i < static_cast<int32>(EOWSkillType::Unknown); i++)
	{
		EOWSkillType SkillType = static_cast<EOWSkillType>(i);
		SkillData.Add(SkillType, FOWSkillData(SkillType));
	}
}

void AOWSkillManager::AddSkillXP(EOWSkillType SkillType, float XP)
{
	if (SkillData.Contains(SkillType))
	{
		SkillData[SkillType].CurrentXP += static_cast<int32>(XP);
		SkillData[SkillType].TotalActionsPerformed++;

		// Check for level up
		while (SkillData[SkillType].CanLevelUp())
		{
			SkillData[SkillType].LevelUp();
		}

		// Save to shard database
		if (HasAuthority())
		{
			// TODO: Save to shard database
			// SaveSkillData(TEXT("Server"), SkillData);
		}
	}
}

void AOWSkillManager::PerformAction(EOWActionType ActionType)
{
	if (SkillData.Contains(EOWSkillType::Unknown))
	{
		// TODO: Map action to skill and add XP
	}
}

int32 AOWSkillManager::GetSkillLevel(EOWSkillType SkillType) const
{
	if (SkillData.Contains(SkillType))
	{
		return SkillData[SkillType].Level;
	}
	return 1;
}

TMap<EOWSkillType, FOWSkillData> AOWSkillManager::GetSkillData() const
{
	return SkillData;
}

int32 AOWSkillManager::CalculateHitpoints() const
{
	// Average of previous 4 skills
	int32 TotalLevel = 0;
	int32 SkillCount = 0;

	TArray<EOWSkillType> PreviousSkills;
	PreviousSkills.Add(EOWSkillType::Acrobatics);
	PreviousSkills.Add(EOWSkillType::Melee);
	PreviousSkills.Add(EOWSkillType::Ranged);
	PreviousSkills.Add(EOWSkillType::Magic);

	for (const EOWSkillType& Skill : PreviousSkills)
	{
		if (SkillData.Contains(Skill))
		{
			TotalLevel += SkillData[Skill].Level;
			SkillCount++;
		}
	}

	if (SkillCount > 0)
	{
		return TotalLevel / SkillCount;
	}
	return 1;
}

void AOWSkillManager::SetDatabaseInfo(const FOWDatabaseInfo& InDatabaseInfo)
{
	DatabaseInfo = InDatabaseInfo;
	if (HasAuthority())
	{
		OnRep_DatabaseInfo();
	}
}

FOWDatabaseInfo AOWSkillManager::GetDatabaseInfo() const
{
	return DatabaseInfo;
}

bool AOWSkillManager::ConnectToDatabase()
{
	// TODO: Implement database connection
	// This is a placeholder for database connection logic
	return true;
}

bool AOWSkillManager::SyncToMasterDatabase()
{
	// TODO: Implement sync to master database
	// This is a placeholder for database sync logic
	return true;
}

bool AOWSkillManager::SyncFromMasterDatabase()
{
	// TODO: Implement sync from master database
	// This is a placeholder for database sync logic
	return true;
}

bool AOWSkillManager::SaveSkillData(const FString& PlayerId, const TMap<EOWSkillType, FOWSkillData>& SkillData)
{
	// TODO: Implement skill data save to database
	// This is a placeholder for database save logic
	return true;
}

bool AOWSkillManager::LoadSkillData(const FString& PlayerId, TMap<EOWSkillType, FOWSkillData>& OutSkillData)
{
	// TODO: Implement skill data load from database
	// This is a placeholder for database load logic
	return true;
}

void AOWSkillManager::OnRep_SkillData()
{
	// Handle client-side replication
	// This is called when skill data changes on server
}

void AOWSkillManager::OnRep_DatabaseInfo()
{
	// Handle client-side replication for database info
}

void AOWSkillManager::BeginPlay()
{
	Super::BeginPlay();

	// Connect to shard database
	ConnectToDatabase();

	// Sync from master database
	SyncFromMasterDatabase();
}

void AOWSkillManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Periodically sync with master database
	static float SyncTimer = 0.0f;
	SyncTimer += DeltaTime;

	if (SyncTimer >= 30.0f) // Sync every 30 seconds
	{
		SyncToMasterDatabase();
		SyncTimer = 0.0f;
	}
}
