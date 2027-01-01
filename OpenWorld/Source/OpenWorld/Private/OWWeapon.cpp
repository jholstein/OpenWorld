// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWWeapon.h"
#include "OWCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

AOWWeapon::AOWWeapon()
{
	PrimaryActorTick.bCanEverTick = true;

	LastFireTime = 0.0f;
}

void AOWWeapon::BeginPlay()
{
	Super::BeginPlay();

	CurrentAmmo = MaxAmmo;
}

void AOWWeapon::Fire()
{
	if (CurrentAmmo <= 0)
	{
		Reload();
		return;
	}

	CurrentAmmo--;
	LastFireTime = GetWorld()->TimeSeconds;

	// Get owner character
	AOWCharacter* OwnerCharacter = Cast<AOWCharacter>(GetOwner());
	if (!OwnerCharacter)
	{
		return;
	}

	// Get weapon location and rotation
	FVector WeaponLocation = GetComponentLocation();
	FRotator WeaponRotation = GetComponentRotation();

	// Calculate muzzle location
	FVector MuzzleLocation = WeaponLocation + WeaponRotation.Vector() * 100.0f;
	FRotator MuzzleRotation = WeaponRotation;

	// Fire bullet
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = OwnerCharacter;

	// Spawn projectile
	class AOWProjectile* Projectile = GetWorld()->SpawnActor<AOWProjectile>(SpawnParams, MuzzleLocation, MuzzleRotation);
	if (Projectile)
	{
		Projectile->SetDamage(Damage);
		Projectile->SetRange(Range);
		Projectile->SetOwnerCharacter(OwnerCharacter);
	}
}

void AOWWeapon::StartFire()
{
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AOWWeapon::Fire, FireRate, true);
}

void AOWWeapon::StopFire()
{
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

void AOWWeapon::Reload()
{
	if (ReserveAmmo > 0)
	{
		int32 AmmoNeeded = MaxAmmo - CurrentAmmo;
		int32 AmmoToReload = FMath::Min(AmmoNeeded, ReserveAmmo);

		CurrentAmmo += AmmoToReload;
		ReserveAmmo -= AmmoToReload;
	}
}
