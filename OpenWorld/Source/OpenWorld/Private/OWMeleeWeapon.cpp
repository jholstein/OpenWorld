// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWMeleeWeapon.h"
#include "OWCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

AOWMeleeWeapon::AOWMeleeWeapon()
{
	bIsMeleeAttacking = false;
	LastMeleeTime = 0.0f;

	// Set melee defaults
	MeleeRange = 200.0f;
	MeleeDamage = 25.0f;
	MeleeSwingDuration = 0.3f;
	MeleeCooldown = 0.5f;

	// Create visual component for melee weapon
	MeleeWeaponComponent = CreateDefaultSubobject<USceneComponent>(TEXT("MeleeWeaponComponent"));
	MeleeWeaponComponent->SetupAttachment(GetRootComponent());

	// Create collision component for melee attack
	MeleeCollisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("MeleeCollisionComponent"));
	MeleeCollisionComponent->SetupAttachment(MeleeWeaponComponent);
	MeleeCollisionComponent->SetBoxExtent(FVector(50.0f, 50.0f, 50.0f));
	MeleeCollisionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MeleeCollisionComponent->SetCollisionObjectType(ECollisionChannel::ECC_GameTraceChannel1);
	MeleeCollisionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	MeleeCollisionComponent->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	MeleeCollisionComponent->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	MeleeCollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
}

void AOWMeleeWeapon::BeginPlay()
{
	Super::BeginPlay();

	// Initialize hit result
	LastHitResult.HitLocation = FVector::ZeroVector;
	LastHitResult.HitNormal = FVector::ZeroVector;
	LastHitResult.HitActor = nullptr;
	LastHitResult.DamageDealt = 0.0f;
}

void AOWMeleeWeapon::MeleeAttack()
{
	// Check if we're on cooldown
	if (GetWorld()->TimeSeconds - LastMeleeTime < MeleeCooldown)
	{
		return;
	}

	bIsMeleeAttacking = true;
	LastMeleeTime = GetWorld()->TimeSeconds;

	// Get owner character
	AOWCharacter* OwnerCharacter = Cast<AOWCharacter>(GetOwner());
	if (!OwnerCharacter)
	{
		bIsMeleeAttacking = false;
		return;
	}

	// Get attack direction
	FRotator AttackRotation = OwnerCharacter->GetControlRotation();
	FVector AttackDirection = AttackRotation.Vector();

	// Get attack origin
	FVector AttackOrigin = OwnerCharacter->GetCamera()->GetComponentLocation();

	// Set up collision query
	TArray<FHitResult> HitResults;
	FCollisionShape CollisionShape = FCollisionShape::MakeSphere(MeleeRange);

	// Perform sweep
	bool bHit = GetWorld()->SweepMultiByChannel(HitResults, AttackOrigin, AttackOrigin + AttackDirection * MeleeRange,
	                                             FQuat::Identity, ECC_GameTraceChannel1, CollisionShape);

	// Visual debug (server only)
	if (GetWorld()->IsServer())
	{
		DrawDebugSweepSphere(GetWorld(), AttackOrigin, MeleeRange, AttackDirection, FColor::Red, false, MeleeSwingDuration);
	}

	// Process hits
	for (const FHitResult& Hit : HitResults)
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && HitActor != OwnerCharacter)
		{
			// Apply damage
			FPointDamageEvent DamageEvent;
			DamageEvent.Damage = MeleeDamage;
			DamageEvent.HitInfo = Hit;
			DamageEvent.ShotDirection = AttackDirection;

			HitActor->TakeDamage(MeleeDamage, DamageEvent, OwnerCharacter->GetController(), OwnerCharacter);

			// Store hit result
			LastHitResult.HitLocation = Hit.ImpactPoint;
			LastHitResult.HitNormal = Hit.ImpactNormal;
			LastHitResult.HitActor = HitActor;
			LastHitResult.DamageDealt = MeleeDamage;

			// Visual debug for hit
			if (GetWorld()->IsServer())
			{
				DrawDebugPoint(GetWorld(), Hit.ImpactPoint, 10.0f, FColor::Green, false, MeleeSwingDuration);
			}
		}
	}

	// Set timer for cooldown
	GetWorld()->GetTimerManager().SetTimer(CooldownTimerHandle, this, &AOWMeleeWeapon::MeleeAttackCooldownExpired, MeleeCooldown, false);
}

void AOWMeleeWeapon::StartMeleeAttack()
{
	// Check cooldown
	if (GetWorld()->TimeSeconds - LastMeleeTime < MeleeCooldown)
	{
		return;
	}

	MeleeAttack();
}

void AOWMeleeWeapon::StopMeleeAttack()
{
	// Stop any ongoing swing
	GetWorld()->GetTimerManager().ClearTimer(MeleeTimerHandle);
	bIsMeleeAttacking = false;
}

void AOWMeleeWeapon::StopMeleeAttackImmediate()
{
	StopMeleeAttack();
}

void AOWMeleeWeapon::MeleeAttackCooldownExpired()
{
	bIsMeleeAttacking = false;
}
