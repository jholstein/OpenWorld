// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWSkill.h"
#include "OWPlayerState.h"
#include "Net/UnrealNetwork.h"

AOWSkillActor::AOWSkillActor()
{
	PrimaryActorTick.bCanEverTick = true;

	// Initialize skill data
	for (int32 i = 0; i < static_cast<int32>(EOWSkillType::Unknown); i++)
	{
		EOWSkillType SkillType = static_cast<EOWSkillType>(i);
		SkillData.Add(SkillType, FOWSkillData(SkillType));
	}

	// Initialize action data
	for (int32 i = 0; i < static_cast<int32>(EOWActionType::Unknown); i++)
	{
		EOWActionType ActionType = static_cast<EOWActionType>(i);
		ActionData.Add(ActionType, FOWActionData(ActionType));
	}
}

void AOWSkillActor::AddSkillXP(EOWSkillType SkillType, float XP)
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

void AOWSkillActor::PerformAction(EOWActionType ActionType)
{
	if (ActionData.Contains(ActionType))
	{
		ActionData[ActionType].Count++;
		ActionData[ActionType].XPGenerated += CalculateActionXP(ActionType);

		// Map action to skill
		EOWSkillType SkillType = MapActionToSkill(ActionType);

		if (SkillType != EOWSkillType::Unknown)
		{
			// Calculate XP from action
			float ActionXP = CalculateActionXP(ActionType);
			AddSkillXP(SkillType, ActionXP);
		}

		// Replicate to clients
		if (HasAuthority())
		{
			OnRep_ActionData();
		}
	}
}

int32 AOWSkillActor::GetSkillLevel(EOWSkillType SkillType) const
{
	if (SkillData.Contains(SkillType))
	{
		return SkillData[SkillType].Level;
	}
	return 1;
}

TMap<EOWSkillType, FOWSkillData> AOWSkillActor::GetSkillData() const
{
	return SkillData;
}

int32 AOWSkillActor::CalculateHitpoints() const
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

void AOWSkillActor::OnRep_SkillData()
{
	// Handle client-side replication
	// This is called when skill data changes on server
	// Override in subclasses for client-side effects
}

void AOWSkillActor::OnRep_ActionData()
{
	// Handle client-side replication
	// This is called when action data changes on server
	// Override in subclasses for client-side effects
}

// Helper function to calculate XP from action
float AOWSkillActor::CalculateActionXP(EOWActionType ActionType) const
{
	// Base XP values for each action
	switch (ActionType)
	{
	case EOWActionType::Jumping:
	case EOWActionType::Dodging:
	case EOWActionType::AttackingInMelee:
	case EOWActionType::Swimming:
		return 10.0f;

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
		return 15.0f;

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
		return 20.0f;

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
		return 25.0f;

	case EOWActionType::MakingFood:
		return 30.0f;

	default:
		return 10.0f;
	}
}

// Helper function to map action to skill
EOWSkillType AOWSkillActor::MapActionToSkill(EOWActionType ActionType) const
{
	switch (ActionType)
	{
	case EOWActionType::Jumping:
	case EOWActionType::Dodging:
	case EOWActionType::GrapplingGun:
		return EOWSkillType::Acrobatics;

	case EOWActionType::MakingPotions:
	case EOWActionType::GatheringHerbs:
		return EOWSkillType::Alchemy;

	case EOWActionType::MakingWoodItems:
	case EOWActionType::MakingFurniture:
	case EOWActionType::MakingArrows:
		return EOWSkillType::Carpentry;

	case EOWActionType::MakingFood:
	case EOWActionType::ServingFood:
	case EOWActionType::PackagingFood:
		return EOWSkillType::Cooking;

	case EOWActionType::CreatingMiscItems:
	case EOWActionType::DeconstructingItems:
	case EOWActionType::CraftingLeatherItems:
		return EOWSkillType::Crafting;

	case EOWActionType::HoldingRites:
	case EOWActionType::PrayingAtShrines:
		return EOWSkillType::Faith;

	case EOWActionType::FarmingCrops:
	case EOWActionType::GatheringCrops:
	case EOWActionType::TendingToCrops:
		return EOWSkillType::Farming;

	case EOWActionType::GatheringLeather:
	case EOWActionType::GatheringMeat:
	case EOWActionType::KillingWildlife:
		return EOWSkillType::Hunting;

	case EOWActionType::CuttingTrees:
	case EOWActionType::MakingWoodPlanks:
	case EOWActionType::CuttingLogsIntoPlanks:
		return EOWSkillType::Logging;

	case EOWActionType::UsingMagic:
	case EOWActionType::StudyingScrolls:
		return EOWSkillType::BlackMagic;

	case EOWActionType::WorkingWithStone:
	case EOWActionType::MakingBricks:
	case EOWActionType::Building:
		return EOWSkillType::Masonry;

	case EOWActionType::AttackingInMelee:
	case EOWActionType::Wrestling:
		return EOWSkillType::Grappling;

	case EOWActionType::DefendingInMelee:
		return EOWSkillType::Block;

	case EOWActionType::UsingTwoHanded:
		return EOWSkillType::TwoHanded;

	case EOWActionType::MiningRocks:
	case EOWActionType::MiningStone:
		return EOWSkillType::Mining;

	case EOWActionType::EnchantingEquipment:
	case EOWActionType::CreatingEnchantmentSupplies:
		return EOWSkillType::Runelore;

	case EOWActionType::HittingWithBows:
	case EOWActionType::HittingWithGuns:
		return EOWSkillType::Ranged;

	case EOWActionType::WorkingWithOre:
	case EOWActionType::MakingMetalItems:
		return EOWSkillType::Smelting;

	case EOWActionType::Pickpocketing:
	case EOWActionType::Sneaking:
	case EOWActionType::SneakAttacks:
		return EOWSkillType::Stealth;

	case EOWActionType::CollectingSummoningSouls:
	case EOWActionType::SummoningCreatures:
		return EOWSkillType::Summoning;

	case EOWActionType::Swimming:
		return EOWSkillType::Swimming;

	default:
		return EOWSkillType::Unknown;
	}
}
