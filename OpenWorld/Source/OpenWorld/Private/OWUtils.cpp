// Copyright Epic Games, Inc. All Rights Reserved.

#include "OWUtils.h"

FString UOWUtils::IntToString(int32 Value)
{
	return FString::FromInt(Value);
}

int32 UOWUtils::StringToInt(const FString& Value)
{
	return FCString::Atoi(*Value);
}

FVector2D UOWUtils::VectorToVector2D(const FVector& Vector)
{
	return FVector2D(Vector.X, Vector.Y);
}

FVector UOWUtils::Vector2DToVector(const FVector2D& Vector, float Z)
{
	return FVector(Vector.X, Vector.Y, Z);
}

float UOWUtils::Distance2D(const FVector& A, const FVector& B)
{
	return FVector2D::Distance(A, B);
}

bool UOWUtils::IsPointInRegion(const FVector& Point, const FVector2D& Min, const FVector2D& Max)
{
	return Point.X >= Min.X && Point.X <= Max.X &&
	       Point.Y >= Min.Y && Point.Y <= Max.Y;
}

FString UOWUtils::GetShardIdFromLocation(const FVector& Location, const FVector2D& Min, const FVector2D& Max)
{
	if (IsPointInRegion(Location, Min, Max))
	{
		return TEXT("0");
	}
	return TEXT("");
}

int32 UOWUtils::GetLayerIdFromPlayerCount(int32 PlayerCount, int32 MaxPlayersPerLayer)
{
	if (MaxPlayersPerLayer <= 0)
	{
		return 0;
	}
	return FMath::CeilToInt(PlayerCount / (float)MaxPlayersPerLayer);
}
