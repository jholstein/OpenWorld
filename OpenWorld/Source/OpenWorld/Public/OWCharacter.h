// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWCharacter.generated.h"

UCLASS()
class OPENWORLD_API AOWCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Constructor
	AOWCharacter();

	// BeginPlay override
	virtual void BeginPlay() override;

	// Input handlers
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// Movement functions
	UFUNCTION(BlueprintCallable)
	void JumpAction();

	UFUNCTION(BlueprintCallable)
	void StopJumping();

	// Shooting functions
	UFUNCTION(BlueprintCallable)
	void Shoot();

	UFUNCTION(BlueprintCallable)
	void StartFire();

	UFUNCTION(BlueprintCallable)
	void StopFire();

	// Melee functions
	UFUNCTION(BlueprintCallable)
	void MeleeAttack();

	UFUNCTION(BlueprintCallable)
	void StartMeleeAttack();

	UFUNCTION(BlueprintCallable)
	void StopMeleeAttack();

	// Timer handles for firing
	FTimerHandle FireTimerHandle;

	// Timer handles for melee
	FTimerHandle MeleeTimerHandle;

	// Movement functions
	UFUNCTION(BlueprintCallable)
	void MoveForward(float Value);

	UFUNCTION(BlueprintCallable)
	void MoveRight(float Value);

	UFUNCTION(BlueprintCallable)
	void LookUp(float Value);

	UFUNCTION(BlueprintCallable)
	void Turn(float Value);

	// Get camera component
	UFUNCTION(BlueprintCallable, BlueprintPure)
	UCameraComponent* GetCamera() const { return CameraComponent; }

	// Get mesh component
	UFUNCTION(BlueprintCallable, BlueprintPure)
	class USkeletalMeshComponent* GetMesh() const { return GetMesh(); }

protected:
	// Camera component for FPS/TPS view
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	UCameraComponent* CameraComponent;

	// Spring arm for camera
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	USpringArmComponent* SpringArmComponent;

	// Fire rate
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Combat")
	float FireRate = 0.1f;

	// Last fire time
	float LastFireTime;

	// Jump force
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement")
	float JumpForce = 500.0f;

	// Is jumping
	bool bIsJumping;
};
