// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWProjectile.h"
#include "OWCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

AOWProjectile::AOWProjectile()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create collision sphere
	UCapsuleComponent* CollisionComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionComponent"));
	CollisionComponent->SetCapsuleRadius(5.0f);
	CollisionComponent->SetCapsuleHalfHeight(5.0f);
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionComponent->SetCollisionObjectType(ECollisionChannel::ECC_Projectile);
	CollisionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionComponent->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionComponent->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	RootComponent = CollisionComponent;

	// Create projectile movement component
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->InitialSpeed = InitialSpeed;
	ProjectileMovement->MaxSpeed = InitialSpeed;
	ProjectileMovement->Velocity = FVector(InitialSpeed, 0, 0);
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;

	TravelDistance = 0.0f;
}

void AOWProjectile::BeginPlay()
{
	Super::BeginPlay();

	// Set initial velocity based on rotation
	FRotator Rotation = GetActorRotation();
	SetActorVelocity(Rotation.Vector() * InitialSpeed);

	// Set lifespan
	FTimerHandle LifespanTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(LifespanTimerHandle, this, &AOWProjectile::OnLifespanExpired, Lifespan, false);
}

void AOWProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Check if we've exceeded max range
	if (TravelDistance >= MaxRange)
	{
		Destroy();
		return;
	}

	// Update travel distance
	TravelDistance += ProjectileMovement->Velocity.Size() * DeltaTime;
}

void AOWProjectile::OnLifespanExpired()
{
	Destroy();
}

void AOWProjectile::SetActorVelocity(const FVector& Velocity)
{
	ProjectileMovement->Velocity = Velocity;
}
