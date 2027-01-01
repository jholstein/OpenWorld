// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "OWSkill.generated.h"

// Forward declarations
class AOWPlayerState;

// Skill types
UENUM(BlueprintType)
enum class EOWSkillType : uint8
{
	// Combat Skills
	Grappling,
	DualWield,
	OneHanded,
	TwoHanded,
	Block,
	
	// Magic Skills
	BlackMagic,
	WhiteMagic,
	BlueMagic,
	RedMagic,
	
	// Other Skills
	Acrobatics,
	Alchemy,
	Carpentry,
	Cooking,
	Crafting,
	Faith,
	Farming,
	Hitpoints,
	Hunting,
	Logging,
	Masonry,
	Mining,
	Runelore,
	Ranged,
	Smelting,
	Stealth,
	Summoning,
	Swimming,
	Unknown
};

// Action types
UENUM(BlueprintType)
enum class EOWActionType : uint8
{
	// Acrobatics
	Jumping,
	Dodging,
	GrapplingGun,

	//Alchemy
	MakingPotions,
	GatheringHerbs,

	// Carpentry
	MakingWoodItems,
	MakingFurniture,
	MakingArrows,

	// Cooking
	MakingFood,
	ServingFood,
	PackagingFood,

	// Crafting
	CreatingMiscItems,
	DeconstructingItems,
	CraftingLeatherItems,

	// Faith
	HoldingRites,
	PrayingAtShrines,

	// Farming
	FarmingCrops,
	GatheringCrops,
	TendingToCrops,

	// Hunting
	GatheringLeather,
	GatheringMeat,
	KillingWildlife,

	// Logging
	CuttingTrees,
	MakingWoodPlanks,
	CuttingLogsIntoPlanks,

	// Magic
	UsingMagic,
	StudyingScrolls,

	// Masonry
	WorkingWithStone,
	MakingBricks,
	Building,

	// Melee
	AttackingInMelee,
	DefendingInMelee,
	Wrestling,

	// Mining
	MiningRocks,
	MiningStone,

	// Runelore
	EnchantingEquipment,
	CreatingEnchantmentSupplies,

	// Ranged
	HittingWithBows,
	HittingWithGuns,

	// Smelting
	WorkingWithOre,
	MakingMetalItems,

	// Stealth
	Pickpocketing,
	Sneaking,
	SneakAttacks,

	// Summoning
	CollectingSummoningSouls,
	SummoningCreatures,

	// Swimming
	Swimming,

	// Unknown
	Unknown
};

// Skill experience data
USTRUCT(BlueprintType)
struct OPENWORLD_API FOWSkillData
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Skill")
	EOWSkillType SkillType;

	UPROPERTY(BlueprintReadWrite, Category = "Skill")
	int32 Level = 1;

	UPROPERTY(BlueprintReadWrite, Category = "Skill")
	int32 CurrentXP = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Skill")
	int32 RequiredXPForNextLevel = 100;

	UPROPERTY(BlueprintReadWrite, Category = "Skill")
	int32 TotalActionsPerformed = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Skill")
	FString LastAction;

	FOWSkillData() {}

	FOWSkillData(EOWSkillType InType)
		: SkillType(InType), Level(1), CurrentXP(0), RequiredXPForNextLevel(100),
		  TotalActionsPerformed(0), LastAction(TEXT("None"))
	{
	}

	// Calculate XP needed for next level
	UFUNCTION(BlueprintCallable, Category = "Skill")
	int32 GetRequiredXPForNextLevel() const
	{
		return RequiredXPForNextLevel;
	}

	// Check if skill can level up
	UFUNCTION(BlueprintCallable, Category = "Skill")
	bool CanLevelUp() const
	{
		return CurrentXP >= RequiredXPForNextLevel;
	}

	// Level up skill
	UFUNCTION(BlueprintCallable, Category = "Skill")
	void LevelUp()
	{
		Level++;
		CurrentXP -= RequiredXPForNextLevel;
		RequiredXPForNextLevel = static_cast<int32>(RequiredXPForNextLevel * 1.5f);
		if (RequiredXPForNextLevel < 100)
		{
			RequiredXPForNextLevel = 100;
		}
	}
};

// Action experience data
USTRUCT(BlueprintType)
struct OPENWORLD_API FOWActionData
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Action")
	EOWActionType ActionType;

	UPROPERTY(BlueprintReadWrite, Category = "Action")
	int32 Count = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Action")
	float XPGenerated = 0.0f;

	FOWActionData() {}

	FOWActionData(EOWActionType InType)
		: ActionType(InType), Count(0), XPGenerated(0.0f)
	{
	}
};

// Base skill interface
UINTERFACE(MinimalAPI, BlueprintType)
class UOWSkillInterface : public UInterface
{
	GENERATED_BODY()
};

class OPENWORLD_API IOWSkillInterface
{
	GENERATED_BODY()

public:
	// Add XP to a skill
	UFUNCTION(BlueprintCallable, Category = "Skill")
	virtual void AddSkillXP(EOWSkillType SkillType, float XP);

	// Perform an action
	UFUNCTION(BlueprintCallable, Category = "Skill")
	virtual void PerformAction(EOWActionType ActionType);

	// Get skill level
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Skill")
	virtual int32 GetSkillLevel(EOWSkillType SkillType) const;

	// Get all skill data
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Skill")
	virtual TMap<EOWSkillType, FOWSkillData> GetSkillData() const;

	// Calculate hitpoints from other skills
	UFUNCTION(BlueprintCallable, Category = "Skill")
	virtual int32 CalculateHitpoints() const;
};

UCLASS(Abstract, Blueprintable)
class OPENWORLD_API AOWSkillActor : public AActor, public IOWSkillInterface
{
	GENERATED_BODY()

public:
	AOWSkillActor();

	// IOWSkillInterface implementation
	virtual void AddSkillXP(EOWSkillType SkillType, float XP) override;
	virtual void PerformAction(EOWActionType ActionType) override;
	virtual int32 GetSkillLevel(EOWSkillType SkillType) const override;
	virtual TMap<EOWSkillType, FOWSkillData> GetSkillData() const override;
	virtual int32 CalculateHitpoints() const override;

	// Helper functions
	virtual float CalculateActionXP(EOWActionType ActionType) const;
	virtual EOWSkillType MapActionToSkill(EOWActionType ActionType) const;

protected:
	// Skill data
	UPROPERTY(ReplicatedUsing = OnRep_SkillData)
	TMap<EOWSkillType, FOWSkillData> SkillData;

	// Action data
	UPROPERTY(ReplicatedUsing = OnRep_ActionData)
	TMap<EOWActionType, FOWActionData> ActionData;

	// Skill updates
	UFUNCTION()
	virtual void OnRep_SkillData();

	UFUNCTION()
	virtual void OnRep_ActionData();
};
