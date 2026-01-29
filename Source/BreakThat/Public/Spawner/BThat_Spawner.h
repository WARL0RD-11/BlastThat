// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BThat_Spawner.generated.h"

class ABThat_Brick;

UENUM(BlueprintType)
enum class EBrickPattern : uint8
{
	Grid,
	Random,
	Pyramid
};

UCLASS()
class BREAKTHAT_API ABThat_Spawner : public AActor
{
	GENERATED_BODY()
	
public:	
	ABThat_Spawner();
	void SpawnNextWave();
	void OnBrickDestroyed();

	UPROPERTY(EditAnywhere, Category = "Grid")
	int32 GridColumns = 8;

	UPROPERTY(EditAnywhere, Category = "Grid")
	int32 GridRows = 5;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TObjectPtr<class UBoxComponent> SpawnArea;


	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<ABThat_Brick> BrickClass;	

	UPROPERTY(EditAnywhere, Category = "Spawning")
	int32 BaseBrickCount = 20;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	int32 BricksPerWave = 4;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	FVector BrickSpacing = FVector(110.f, 60.f, 0.f);

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TArray<EBrickPattern> PatternRotation;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float WaveDelay = 1.5f;

	int32 CurrentWave = 0;
	int32 AliveBricks = 0;

	FTimerHandle WaveTimer;

	void SpawnByPattern(int32 Count);
	void SpawnGrid(int32 Count);
	void SpawnRandom(int32 Count);
	void SpawnPyramid(int32 Count);

public:	
	virtual void Tick(float DeltaTime) override;

	
	
};
