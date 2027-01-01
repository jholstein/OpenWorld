// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWSkillUI.h"
#include "OWPlayerState.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"

void UOWSkillWidget::UpdateSkillData(int32 InLevel, int32 InCurrentXP, int32 InRequiredXP, int32 InTotalActions)
{
	Level = InLevel;
	CurrentXP = InCurrentXP;
	RequiredXP = InRequiredXP;
	TotalActions = InTotalActions;

	// Update UI components if they exist
	// This is a placeholder for actual UI updates
}

void UOWSkillListWidget::UpdateSkillData(const TMap<EOWSkillType, FOWSkillData>& InSkillData)
{
	SkillData.Empty();

	for (const auto& SkillPair : InSkillData)
	{
		const FOWSkillData& SkillData = SkillPair.Value;

		FOWSkillWidgetData WidgetData;
		WidgetData.SkillType = SkillPair.Key;
		WidgetData.Level = SkillData.Level;
		WidgetData.CurrentXP = SkillData.CurrentXP;
		WidgetData.RequiredXP = SkillData.RequiredXPForNextLevel;
		WidgetData.TotalActions = SkillData.TotalActionsPerformed;

		// Get skill name
		switch (SkillPair.Key)
		{
		case EOWSkillType::Acrobatics:
			WidgetData.SkillName = TEXT("Acrobatics");
			break;
		case EOWSkillType::Alchemy:
			WidgetData.SkillName = TEXT("Alchemy");
			break;
		case EOWSkillType::Carpentry:
			WidgetData.SkillName = TEXT("Carpentry");
			break;
		case EOWSkillType::Cooking:
			WidgetData.SkillName = TEXT("Cooking");
			break;
		case EOWSkillType::Crafting:
			WidgetData.SkillName = TEXT("Crafting");
			break;
		case EOWSkillType::Faith:
			WidgetData.SkillName = TEXT("Faith");
			break;
		case EOWSkillType::Farming:
			WidgetData.SkillName = TEXT("Farming");
			break;
		case EOWSkillType::Hitpoints:
			WidgetData.SkillName = TEXT("Hitpoints");
			break;
		case EOWSkillType::Hunting:
			WidgetData.SkillName = TEXT("Hunting");
			break;
		case EOWSkillType::Logging:
			WidgetData.SkillName = TEXT("Logging");
			break;
		case EOWSkillType::BlackMagic:
			WidgetData.SkillName = TEXT("Black Magic");
			break;
		case EOWSkillType::WhiteMagic:
			WidgetData.SkillName = TEXT("White Magic");
			break;
		case EOWSkillType::BlueMagic:
			WidgetData.SkillName = TEXT("Blue Magic");
			break;
		case EOWSkillType::RedMagic:
			WidgetData.SkillName = TEXT("Red Magic");
			break;
		case EOWSkillType::Masonry:
			WidgetData.SkillName = TEXT("Masonry");
			break;
		case EOWSkillType::Grappling:
			WidgetData.SkillName = TEXT("Grappling");
			break;
		case EOWSkillType::DualWield:
			WidgetData.SkillName = TEXT("Dual Wield");
			break;
		case EOWSkillType::OneHanded:
			WidgetData.SkillName = TEXT("One Handed");
			break;
		case EOWSkillType::TwoHanded:
			WidgetData.SkillName = TEXT("Two Handed");
			break;
		case EOWSkillType::Block:
			WidgetData.SkillName = TEXT("Block");
			break;
		case EOWSkillType::Mining:
			WidgetData.SkillName = TEXT("Mining");
			break;
		case EOWSkillType::Runelore:
			WidgetData.SkillName = TEXT("Runelore");
			break;
		case EOWSkillType::Ranged:
			WidgetData.SkillName = TEXT("Ranged");
			break;
		case EOWSkillType::Smelting:
			WidgetData.SkillName = TEXT("Smelting");
			break;
		case EOWSkillType::Stealth:
			WidgetData.SkillName = TEXT("Stealth");
			break;
		case EOWSkillType::Summoning:
			WidgetData.SkillName = TEXT("Summoning");
			break;
		case EOWSkillType::Swimming:
			WidgetData.SkillName = TEXT("Swimming");
			break;
		default:
			WidgetData.SkillName = TEXT("Unknown");
			break;
		}

		SkillData.Add(WidgetData);
	}
}

TArray<FOWSkillWidgetData> UOWSkillListWidget::GetSkillWidgetData() const
{
	return SkillData;
}

void UOWPlayerSkillHUD::UpdateSkillDisplay(const TMap<EOWSkillType, FOWSkillData>& InSkillData)
{
	SkillWidgets.Empty();

	for (const auto& SkillPair : InSkillData)
	{
		const FOWSkillData& SkillData = SkillPair.Value;

		FOWSkillWidgetData WidgetData;
		WidgetData.SkillType = SkillPair.Key;
		WidgetData.Level = SkillData.Level;
		WidgetData.CurrentXP = SkillData.CurrentXP;
		WidgetData.RequiredXP = SkillData.RequiredXPForNextLevel;
		WidgetData.TotalActions = SkillData.TotalActionsPerformed;

		// Get skill name
		switch (SkillPair.Key)
		{
		case EOWSkillType::Acrobatics:
			WidgetData.SkillName = TEXT("Acrobatics");
			break;
		case EOWSkillType::Alchemy:
			WidgetData.SkillName = TEXT("Alchemy");
			break;
		case EOWSkillType::Carpentry:
			WidgetData.SkillName = TEXT("Carpentry");
			break;
		case EOWSkillType::Cooking:
			WidgetData.SkillName = TEXT("Cooking");
			break;
		case EOWSkillType::Crafting:
			WidgetData.SkillName = TEXT("Crafting");
			break;
		case EOWSkillType::Faith:
			WidgetData.SkillName = TEXT("Faith");
			break;
		case EOWSkillType::Farming:
			WidgetData.SkillName = TEXT("Farming");
			break;
		case EOWSkillType::Hitpoints:
			WidgetData.SkillName = TEXT("Hitpoints");
			break;
		case EOWSkillType::Hunting:
			WidgetData.SkillName = TEXT("Hunting");
			break;
		case EOWSkillType::Logging:
			WidgetData.SkillName = TEXT("Logging");
			break;
		case EOWSkillType::BlackMagic:
			WidgetData.SkillName = TEXT("Black Magic");
			break;
		case EOWSkillType::WhiteMagic:
			WidgetData.SkillName = TEXT("White Magic");
			break;
		case EOWSkillType::BlueMagic:
			WidgetData.SkillName = TEXT("Blue Magic");
			break;
		case EOWSkillType::RedMagic:
			WidgetData.SkillName = TEXT("Red Magic");
			break;
		case EOWSkillType::Masonry:
			WidgetData.SkillName = TEXT("Masonry");
			break;
		case EOWSkillType::Grappling:
			WidgetData.SkillName = TEXT("Grappling");
			break;
		case EOWSkillType::DualWield:
			WidgetData.SkillName = TEXT("Dual Wield");
			break;
		case EOWSkillType::OneHanded:
			WidgetData.SkillName = TEXT("One Handed");
			break;
		case EOWSkillType::TwoHanded:
			WidgetData.SkillName = TEXT("Two Handed");
			break;
		case EOWSkillType::Block:
			WidgetData.SkillName = TEXT("Block");
			break;
		case EOWSkillType::Mining:
			WidgetData.SkillName = TEXT("Mining");
			break;
		case EOWSkillType::Runelore:
			WidgetData.SkillName = TEXT("Runelore");
			break;
		case EOWSkillType::Ranged:
			WidgetData.SkillName = TEXT("Ranged");
			break;
		case EOWSkillType::Smelting:
			WidgetData.SkillName = TEXT("Smelting");
			break;
		case EOWSkillType::Stealth:
			WidgetData.SkillName = TEXT("Stealth");
			break;
		case EOWSkillType::Summoning:
			WidgetData.SkillName = TEXT("Summoning");
			break;
		case EOWSkillType::Swimming:
			WidgetData.SkillName = TEXT("Swimming");
			break;
		default:
			WidgetData.SkillName = TEXT("Unknown");
			break;
		}

		SkillWidgets.Add(SkillPair.Key, WidgetData);
	}

	// Update UI if it exists
	if (SkillListWidget)
	{
		SkillListWidget->UpdateSkillData(InSkillData);
	}
}

void UOWPlayerSkillHUD::ShowSkillUI()
{
	if (SkillListWidget)
	{
		SkillListWidget->SetVisibility(ESlateVisibility::Visible);
	}
}

void UOWPlayerSkillHUD::HideSkillUI()
{
	if (SkillListWidget)
	{
		SkillListWidget->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UOWPlayerSkillHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// Update UI if player state is available
	AOWPlayerState* PlayerState = GetOwningPlayerState<AOWPlayerState>();
	if (PlayerState)
	{
		UpdateSkillDisplay(PlayerState->GetSkillData());
	}
}
