// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWProjectile.generated.h"

UCLASS()
class OPENWORLD_API AOWProjectile : public AActor
{
	GENERATED_BODY()

public:
	// Constructor
	AOWProjectile();

	// BeginPlay
	virtual void BeginPlay() override;

	// Tick function
	virtual void Tick(float DeltaTime) override;

	// Projectile properties
	UFUNCTION(BlueprintCallable, Category = "Projectile")
	void SetDamage(float InDamage) { Damage = InDamage; }

	UFUNCTION(BlueprintCallable, Category = "Projectile")
	void SetRange(float InRange) { MaxRange = InRange; }

	UFUNCTION(BlueprintCallable, Category = "Projectile")
	void SetOwnerCharacter(class AOWCharacter* InOwner) { OwnerCharacter = InOwner; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Projectile")
	float GetDamage() const { return Damage; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Projectile")
	FVector GetVelocity() const { return ProjectileMovement->Velocity; }

protected:
	// Projectile properties
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Projectile")
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile")
	float Damage = 10.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile")
	float MaxRange = 10000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile")
	float InitialSpeed = 1000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile")
	float Lifespan = 5.0f;

	// Owner reference
	UPROPERTY()
	class AOWCharacter* OwnerCharacter;

	// Distance traveled
	float TravelDistance;
};
