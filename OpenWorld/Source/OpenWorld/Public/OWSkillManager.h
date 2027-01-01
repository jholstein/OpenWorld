// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWSkill.h"
#include "OWSkillManager.generated.h"

// Database connection info
USTRUCT(BlueprintType)
struct OPENWORLD_API FOWDatabaseInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Database")
	FString ShardId;

	UPROPERTY(BlueprintReadWrite, Category = "Database")
	FString DatabaseHost;

	UPROPERTY(BlueprintReadWrite, Category = "Database")
	int32 DatabasePort;

	UPROPERTY(BlueprintReadWrite, Category = "Database")
	FString DatabaseName;

	UPROPERTY(BlueprintReadWrite, Category = "Database")
	FString DatabaseUser;

	UPROPERTY(BlueprintReadWrite, Category = "Database")
	FString DatabasePassword;
};

UCLASS()
class OPENWORLD_API AOWSkillManager : public AActor
{
	GENERATED_BODY()

public:
	AOWSkillManager();

	// Skill management
	UFUNCTION(BlueprintCallable, Category = "Skills")
	void AddSkillXP(EOWSkillType SkillType, float XP);

	UFUNCTION(BlueprintCallable, Category = "Skills")
	void PerformAction(EOWActionType ActionType);

	UFUNCTION(BlueprintCallable, Category = "Skills")
	int32 GetSkillLevel(EOWSkillType SkillType) const;

	UFUNCTION(BlueprintCallable, Category = "Skills")
	TMap<EOWSkillType, FOWSkillData> GetSkillData() const;

	UFUNCTION(BlueprintCallable, Category = "Skills")
	int32 CalculateHitpoints() const;

	// Database management
	UFUNCTION(BlueprintCallable, Category = "Database")
	void SetDatabaseInfo(const FOWDatabaseInfo& DatabaseInfo);

	UFUNCTION(BlueprintCallable, Category = "Database")
	FOWDatabaseInfo GetDatabaseInfo() const;

	UFUNCTION(BlueprintCallable, Category = "Database")
	bool ConnectToDatabase();

	UFUNCTION(BlueprintCallable, Category = "Database")
	bool SyncToMasterDatabase();

	UFUNCTION(BlueprintCallable, Category = "Database")
	bool SyncFromMasterDatabase();

	UFUNCTION(BlueprintCallable, Category = "Database")
	bool SaveSkillData(const FString& PlayerId, const TMap<EOWSkillType, FOWSkillData>& SkillData);

	UFUNCTION(BlueprintCallable, Category = "Database")
	bool LoadSkillData(const FString& PlayerId, TMap<EOWSkillType, FOWSkillData>& OutSkillData);

protected:
	UPROPERTY(Replicated)
	FOWDatabaseInfo DatabaseInfo;

	UPROPERTY(Replicated)
	TMap<EOWSkillType, FOWSkillData> SkillData;

	UFUNCTION()
	virtual void OnRep_SkillData();

	UFUNCTION()
	virtual void OnRep_DatabaseInfo();

	UFUNCTION()
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void Tick(float DeltaTime) override;
};
