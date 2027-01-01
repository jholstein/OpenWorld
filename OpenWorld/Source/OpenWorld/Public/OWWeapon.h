// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWWeapon.generated.h"

UCLASS()
class OPENWORLD_API AOWWeapon : public AActor
{
	GENERATED_BODY()

public:
	// Constructor
	AOWWeapon();

	// BeginPlay
	virtual void BeginPlay() override;

	// Weapon functions
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Fire();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StartFire();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StopFire();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Reload();

	// Weapon properties
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Weapon")
	FString GetWeaponName() const { return WeaponName; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Weapon")
	int32 GetCurrentAmmo() const { return CurrentAmmo; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Weapon")
	int32 GetMaxAmmo() const { return MaxAmmo; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Weapon")
	int32 GetReserveAmmo() const { return ReserveAmmo; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Weapon")
	float GetFireRate() const { return FireRate; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Weapon")
	float GetRange() const { return Range; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Weapon")
	float GetDamage() const { return Damage; }

protected:
	// Weapon properties
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	FString WeaponName = TEXT("Default Weapon");

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	int32 MaxAmmo = 30;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	int32 CurrentAmmo = 30;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	int32 ReserveAmmo = 120;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	float FireRate = 0.1f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	float Range = 10000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	float Damage = 10.0f;

	// Last fire time
	float LastFireTime;

	// Fire timer handle
	FTimerHandle FireTimerHandle;
};
