// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWPlayerState.h"
#include "OWShardManager.h"
#include "OWLayerManager.h"
#include "OWSkill.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

AOWPlayerState::AOWPlayerState()
{
	KillCount = 0;
	DeathCount = 0;
	Score = 0;
	CurrentShardId = TEXT("0");
	CurrentLayerId = 0;

	// Initialize skill data
	for (int32 i = 0; i < static_cast<int32>(EOWSkillType::Unknown); i++)
	{
		EOWSkillType SkillType = static_cast<EOWSkillType>(i);
		SkillData.Add(SkillType, FOWSkillData(SkillType));
	}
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

// Skill interface implementation
void AOWPlayerState::AddSkillXP(EOWSkillType SkillType, float XP)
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

		// Replicate to clients
		if (HasAuthority())
		{
			OnRep_SkillData();
		}
	}
}

void AOWPlayerState::PerformAction(EOWActionType ActionType)
{
	// Map action to skill
	EOWSkillType SkillType = EOWSkillType::Unknown;

	switch (ActionType)
	{
	case EOWActionType::Jumping:
	case EOWActionType::Dodging:
	case EOWActionType::GrapplingGun:
		SkillType = EOWSkillType::Acrobatics;
		break;

	case EOWActionType::MakingPotions:
	case EOWActionType::GatheringHerbs:
		SkillType = EOWSkillType::Alchemy;
		break;

	case EOWActionType::MakingWoodItems:
	case EOWActionType::MakingFurniture:
	case EOWActionType::MakingArrows:
		SkillType = EOWSkillType::Carpentry;
		break;

	case EOWActionType::MakingFood:
	case EOWActionType::ServingFood:
	case EOWActionType::PackagingFood:
		SkillType = EOWSkillType::Cooking;
		break;

	case EOWActionType::CreatingMiscItems:
	case EOWActionType::DeconstructingItems:
	case EOWActionType::CraftingLeatherItems:
		SkillType = EOWSkillType::Crafting;
		break;

	case EOWActionType::HoldingRites:
	case EOWActionType::PrayingAtShrines:
		SkillType = EOWSkillType::Faith;
		break;

	case EOWActionType::FarmingCrops:
	case EOWActionType::GatheringCrops:
	case EOWActionType::TendingToCrops:
		SkillType = EOWSkillType::Farming;
		break;

	case EOWActionType::GatheringLeather:
	case EOWActionType::GatheringMeat:
	case EOWActionType::KillingWildlife:
		SkillType = EOWSkillType::Hunting;
		break;

	case EOWActionType::CuttingTrees:
	case EOWActionType::MakingWoodPlanks:
	case EOWActionType::CuttingLogsIntoPlanks:
		SkillType = EOWSkillType::Logging;
		break;

	case EOWActionType::UsingMagic:
	case EOWActionType::StudyingScrolls:
		SkillType = EOWSkillType::BlackMagic;
		break;

	case EOWActionType::WorkingWithStone:
	case EOWActionType::MakingBricks:
	case EOWActionType::Building:
		SkillType = EOWSkillType::Masonry;
		break;

	case EOWActionType::AttackingInMelee:
	case EOWActionType::Wrestling:
		SkillType = EOWSkillType::Grappling;
		break;

	case EOWActionType::DefendingInMelee:
		SkillType = EOWSkillType::Block;
		break;

	case EOWActionType::UsingTwoHanded:
		SkillType = EOWSkillType::TwoHanded;
		break;

	case EOWActionType::MiningRocks:
	case EOWActionType::MiningStone:
		SkillType = EOWSkillType::Mining;
		break;

	case EOWActionType::EnchantingEquipment:
	case EOWActionType::CreatingEnchantmentSupplies:
		SkillType = EOWSkillType::Runelore;
		break;

	case EOWActionType::HittingWithBows:
	case EOWActionType::HittingWithGuns:
		SkillType = EOWSkillType::Ranged;
		break;

	case EOWActionType::WorkingWithOre:
	case EOWActionType::MakingMetalItems:
		SkillType = EOWSkillType::Smelting;
		break;

	case EOWActionType::Pickpocketing:
	case EOWActionType::Sneaking:
	case EOWActionType::SneakAttacks:
		SkillType = EOWSkillType::Stealth;
		break;

	case EOWActionType::CollectingSummoningSouls:
	case EOWActionType::SummoningCreatures:
		SkillType = EOWSkillType::Summoning;
		break;

	case EOWActionType::Swimming:
		SkillType = EOWSkillType::Swimming;
		break;

	default:
		return;
	}

	// Calculate XP based on action
	float ActionXP = 10.0f;
	switch (ActionType)
	{
	case EOWActionType::Jumping:
	case EOWActionType::Dodging:
	case EOWActionType::AttackingInMelee:
	case EOWActionType::Swimming:
		ActionXP = 10.0f;
		break;

	case EOWActionType::GrapplingGun:
	case EOWActionType::DefendingInMelee:
	case EOWActionType::Wrestling:
	case EOWActionType::MakingFood:
	case EOWActionType::FarmingCrops:
	case EOWActionType::GatheringCrops:
	case EOWActionType::MiningRocks:
	case EOWActionType::MiningStone:
	case EOWActionType::UsingMagic:
	case EOWActionType::StudyingScrolls:
	case EOWActionType::GatheringHerbs:
		ActionXP = 15.0f;
		break;

	case EOWActionType::HoldingRites:
	case EOWActionType::PrayingAtShrines:
	case EOWActionType::MakingWoodItems:
	case EOWActionType::MakingFurniture:
	case EOWActionType::MakingArrows:
	case EOWActionType::MakingPotions:
	case EOWActionType::EnchantingEquipment:
	case EOWActionType::MakingMetalItems:
	case EOWActionType::CuttingTrees:
	case EOWActionType::MakingWoodPlanks:
	case EOWActionType::CuttingLogsIntoPlanks:
	case EOWActionType::Sneaking:
		ActionXP = 20.0f;
		break;

	case EOWActionType::ServingFood:
	case EOWActionType::PackagingFood:
	case EOWActionType::TendingToCrops:
	case EOWActionType::GatheringLeather:
	case EOWActionType::GatheringMeat:
	case EOWActionType::KillingWildlife:
	case EOWActionType::CreatingMiscItems:
	case EOWActionType::DeconstructingItems:
	case EOWActionType::CraftingLeatherItems:
	case EOWActionType::WorkingWithStone:
	case EOWActionType::MakingBricks:
	case EOWActionType::Building:
	case EOWActionType::HittingWithBows:
	case EOWActionType::HittingWithGuns:
	case EOWActionType::CreatingEnchantmentSupplies:
	case EOWActionType::WorkingWithOre:
	case EOWActionType::Pickpocketing:
	case EOWActionType::SneakAttacks:
	case EOWActionType::CollectingSummoningSouls:
	case EOWActionType::SummoningCreatures:
		ActionXP = 25.0f;
		break;

	default:
		ActionXP = 10.0f;
		break;
	}

	AddSkillXP(SkillType, ActionXP);
}

int32 AOWPlayerState::GetSkillLevel(EOWSkillType SkillType) const
{
	if (SkillData.Contains(SkillType))
	{
		return SkillData[SkillType].Level;
	}
	return 1;
}

TMap<EOWSkillType, FOWSkillData> AOWPlayerState::GetSkillData() const
{
	return SkillData;
}

int32 AOWPlayerState::CalculateHitpoints() const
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

void AOWPlayerState::OnRep_SkillData()
{
	// Handle client-side replication
	// This is called when skill data changes on server
	// Override in subclasses for client-side effects
}
