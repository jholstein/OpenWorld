// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWCharacter.h"
#include "OWProjectile.h"
#include "OWMeleeWeapon.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/InputSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

// Sets default values
AOWCharacter::AOWCharacter()
{
	// Set this character to call Tick() every frame
	PrimaryActorTick.bCanEverTick = true;

	// Create camera component
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	CameraComponent->SetupAttachment(GetMesh(), FName("head"));
	CameraComponent->bUsePawnControlRotation = true;

	// Create spring arm for camera
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComponent->SetupAttachment(CameraComponent);
	SpringArmComponent->bUsePawnControlRotation = true;
	SpringArmComponent->TargetArmLength = 300.0f;
	SpringArmComponent->SocketOffset = FVector(0.0f, 0.0f, 50.0f);

	// Configure character movement
	GetCharacterMovement()->JumpZVelocity = JumpForce;
	GetCharacterMovement()->AirControl = 0.3f;
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.0f;

	LastFireTime = 0.0f;
	bIsJumping = false;
}

// BeginPlay
void AOWCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Attach camera to character
	if (SpringArmComponent && CameraComponent)
	{
		CameraComponent->AttachToComponent(SpringArmComponent, FAttachmentTransformRules::KeepRelativeTransform);
	}
}

// Setup input
void AOWCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	check(PlayerInputComponent);

	// Movement bindings
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &AOWCharacter::JumpAction);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &AOWCharacter::StopJumping);

	PlayerInputComponent->BindAxis("MoveForward", this, &AOWCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AOWCharacter::MoveRight);

	// Camera bindings
	PlayerInputComponent->BindAxis("LookUp", this, &AOWCharacter::LookUp);
	PlayerInputComponent->BindAxis("Turn", this, &AOWCharacter::Turn);

	// Shooting bindings
	PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &AOWCharacter::StartFire);
	PlayerInputComponent->BindAction("Fire", IE_Released, this, &AOWCharacter::StopFire);

	// Melee bindings
	PlayerInputComponent->BindAction("Melee", IE_Pressed, this, &AOWCharacter::StartMeleeAttack);
	PlayerInputComponent->BindAction("Melee", IE_Released, this, &AOWCharacter::StopMeleeAttack);
}

// Jump action
void AOWCharacter::JumpAction()
{
	if (!bIsJumping)
	{
		bIsJumping = true;
		Jump();
	}
}

// Stop jumping
void AOWCharacter::StopJumping()
{
	bIsJumping = false;
	StopJumping();
}

// Shoot
void AOWCharacter::Shoot()
{
	// Get camera location and rotation
	FVector CameraLocation = CameraComponent->GetComponentLocation();
	FRotator CameraRotation = CameraComponent->GetComponentRotation();

	// Calculate muzzle location
	FVector MuzzleLocation = CameraLocation + CameraRotation.Vector() * 100.0f;
	FRotator MuzzleRotation = CameraRotation;

	// Create bullet spawn parameters
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;

	// Spawn bullet - using AOWProjectile
	class AOWProjectile* Bullet = GetWorld()->SpawnActor<AOWProjectile>(SpawnParams, MuzzleLocation, MuzzleRotation);
	if (Bullet)
	{
		// Set bullet direction
		Bullet->SetActorRotation(MuzzleRotation);
	}
}

// Start fire
void AOWCharacter::StartFire()
{
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AOWCharacter::Shoot, FireRate, true);
}

// Stop fire
void AOWCharacter::StopFire()
{
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

// Move forward
void AOWCharacter::MoveForward(float Value)
{
	if (Value != 0.0f)
	{
		// Get controller rotation
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// Get forward vector
		const FVector Direction = FRotationMatrix(YawRotation).GetColumn(0);
		AddMovementInput(Direction, Value);
	}
}

// Move right
void AOWCharacter::MoveRight(float Value)
{
	if (Value != 0.0f)
	{
		// Get controller rotation
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// Get right vector
		const FVector Direction = FRotationMatrix(YawRotation).GetColumn(1);
		AddMovementInput(Direction, Value);
	}
}

// Look up
void AOWCharacter::LookUp(float Value)
{
	CameraComponent->AddLocalRotation(FRotator(Value, 0, 0));
}

// Turn
void AOWCharacter::Turn(float Value)
{
	AddControllerYawInput(Value);
}

// Melee attack
void AOWCharacter::MeleeAttack()
{
	// Get current weapon (if any)
	TArray<AOWWeapon*> Weapons;
	GetComponents<AOWWeapon>(Weapons);

	for (AOWWeapon* Weapon : Weapons)
	{
		AOWMeleeWeapon* MeleeWeapon = Cast<AOWMeleeWeapon>(Weapon);
		if (MeleeWeapon)
		{
			MeleeWeapon->MeleeAttack();
		}
	}
}

// Start melee attack
void AOWCharacter::StartMeleeAttack()
{
	MeleeAttack();
}

// Stop melee attack
void AOWCharacter::StopMeleeAttack()
{
	// Stop any ongoing swing
	GetWorldTimerManager().ClearTimer(MeleeTimerHandle);
}
