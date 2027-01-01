// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OWSkill.h"
#include "OWSkillUI.generated.h"

// Skill widget data
USTRUCT(BlueprintType)
struct OPENWORLD_API FOWSkillWidgetData
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	EOWSkillType SkillType;

	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	FString SkillName;

	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	int32 Level = 1;

	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	int32 CurrentXP = 0;

	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	int32 RequiredXP = 100;

	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	int32 TotalActions = 0;
};

UCLASS()
class OPENWORLD_API UOWSkillWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	EOWSkillType SkillType;

	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	int32 Level = 1;

	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	int32 CurrentXP = 0;

	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	int32 RequiredXP = 100;

	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	int32 TotalActions = 0;

	UFUNCTION(BlueprintCallable, Category = "SkillUI")
	void UpdateSkillData(int32 InLevel, int32 InCurrentXP, int32 InRequiredXP, int32 InTotalActions);
};

UCLASS()
class OPENWORLD_API UOWSkillListWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	TArray<FOWSkillWidgetData> SkillData;

	UFUNCTION(BlueprintCallable, Category = "SkillUI")
	void UpdateSkillData(const TMap<EOWSkillType, FOWSkillData>& InSkillData);

	UFUNCTION(BlueprintCallable, Category = "SkillUI")
	TArray<FOWSkillWidgetData> GetSkillWidgetData() const;
};

UCLASS()
class OPENWORLD_API UOWPlayerSkillHUD : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	TMap<EOWSkillType, FOWSkillWidgetData> SkillWidgets;

	UFUNCTION(BlueprintCallable, Category = "SkillUI")
	void UpdateSkillDisplay(const TMap<EOWSkillType, FOWSkillData>& InSkillData);

	UFUNCTION(BlueprintCallable, Category = "SkillUI")
	void ShowSkillUI();

	UFUNCTION(BlueprintCallable, Category = "SkillUI")
	void HideSkillUI();

protected:
	UPROPERTY(BlueprintReadWrite, Category = "SkillUI")
	UOWSkillListWidget* SkillListWidget;

	UFUNCTION()
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
