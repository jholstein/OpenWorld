// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "OWUtils.generated.h"

UCLASS()
class OPENWORLD_API UOWUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	// Shard utilities
	UFUNCTION(BlueprintCallable, Category = "OpenWorld|Utils")
	static FString IntToString(int32 Value);

	UFUNCTION(BlueprintCallable, Category = "OpenWorld|Utils")
	static int32 StringToInt(const FString& Value);

	// Vector utilities
	UFUNCTION(BlueprintCallable, Category = "OpenWorld|Utils")
	static FVector2D VectorToVector2D(const FVector& Vector);

	UFUNCTION(BlueprintCallable, Category = "OpenWorld|Utils")
	static FVector Vector2DToVector(const FVector2D& Vector, float Z = 0.0f);

	// Distance utilities
	UFUNCTION(BlueprintCallable, Category = "OpenWorld|Utils")
	static float Distance2D(const FVector& A, const FVector& B);

	UFUNCTION(BlueprintCallable, Category = "OpenWorld|Utils")
	static bool IsPointInRegion(const FVector& Point, const FVector2D& Min, const FVector2D& Max);

	// Shard utilities
	UFUNCTION(BlueprintCallable, Category = "OpenWorld|Utils")
	static FString GetShardIdFromLocation(const FVector& Location, const FVector2D& Min, const FVector2D& Max);

	UFUNCTION(BlueprintCallable, Category = "OpenWorld|Utils")
	static int32 GetLayerIdFromPlayerCount(int32 PlayerCount, int32 MaxPlayersPerLayer);
};
