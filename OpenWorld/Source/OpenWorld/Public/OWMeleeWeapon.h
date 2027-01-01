// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "OWWeapon.h"
#include "OWMeleeWeapon.generated.h"

// Melee hit result
USTRUCT(BlueprintType)
struct OPENWORLD_API FOWMeleeHitResult
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Melee")
	FVector HitLocation;

	UPROPERTY(BlueprintReadWrite, Category = "Melee")
	FVector HitNormal;

	UPROPERTY(BlueprintReadWrite, Category = "Melee")
	AActor* HitActor;

	UPROPERTY(BlueprintReadWrite, Category = "Melee")
	float DamageDealt;
};

UCLASS()
class OPENWORLD_API AOWMeleeWeapon : public AOWWeapon
{
	GENERATED_BODY()

public:
	// Constructor
	AOWMeleeWeapon();

	// BeginPlay override
	virtual void BeginPlay() override;

	// Melee attack functions
	UFUNCTION(BlueprintCallable, Category = "Melee")
	void MeleeAttack();

	UFUNCTION(BlueprintCallable, Category = "Melee")
	void StartMeleeAttack();

	UFUNCTION(BlueprintCallable, Category = "Melee")
	void StopMeleeAttack();

	UFUNCTION(BlueprintCallable, Category = "Melee")
	void StopMeleeAttackImmediate();

	// Melee properties
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Melee")
	float GetMeleeRange() const { return MeleeRange; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Melee")
	float GetMeleeDamage() const { return MeleeDamage; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Melee")
	float GetMeleeSwingDuration() const { return MeleeSwingDuration; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Melee")
	float GetMeleeCooldown() const { return MeleeCooldown; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Melee")
	FString GetMeleeName() const { return MeleeName; }

	// Setters for melee properties
	UFUNCTION(BlueprintCallable, Category = "Melee")
	void SetMeleeRange(float InRange) { MeleeRange = InRange; }

	UFUNCTION(BlueprintCallable, Category = "Melee")
	void SetMeleeDamage(float InDamage) { MeleeDamage = InDamage; }

	UFUNCTION(BlueprintCallable, Category = "Melee")
	void SetMeleeSwingDuration(float InDuration) { MeleeSwingDuration = InDuration; }

	UFUNCTION(BlueprintCallable, Category = "Melee")
	void SetMeleeCooldown(float InCooldown) { MeleeCooldown = InCooldown; }

	// Get hit result from last attack
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Melee")
	FOWMeleeHitResult GetLastHitResult() const { return LastHitResult; }

protected:
	// Melee properties
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Melee")
	FString MeleeName = TEXT("Melee Attack");

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Melee")
	float MeleeRange = 200.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Melee")
	float MeleeDamage = 25.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Melee")
	float MeleeSwingDuration = 0.3f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Melee")
	float MeleeCooldown = 0.5f;

	// Last hit result
	UPROPERTY(BlueprintReadWrite, Category = "Melee")
	FOWMeleeHitResult LastHitResult;

	// Melee timer handles
	FTimerHandle MeleeTimerHandle;
	FTimerHandle CooldownTimerHandle;

	// Is melee attacking
	bool bIsMeleeAttacking;

	// Last melee time
	float LastMeleeTime;

	// Melee weapon component (visual representation)
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Melee")
	class USceneComponent* MeleeWeaponComponent;

	// Melee collision component
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Melee")
	class UBoxComponent* MeleeCollisionComponent;
};
