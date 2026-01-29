// Fill out your copyright notice in the Description page of Project Settings.


#include "Spawner/BThat_Spawner.h"
#include "Components/BoxComponent.h"
#include "Breakable/BThat_Brick.h"
#include <GameMode/BlastThat_GameModeBase.h>


ABThat_Spawner::ABThat_Spawner()
{
	PrimaryActorTick.bCanEverTick = false;

	SpawnArea = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnArea"));	
	RootComponent = SpawnArea;	

	SpawnArea->SetCollisionEnabled(ECollisionEnabled::NoCollision);

}

void ABThat_Spawner::BeginPlay()
{
	Super::BeginPlay();
	SpawnNextWave();
}

void ABThat_Spawner::SpawnNextWave()
{
	if (!BrickClass) return;

	CurrentWave++;

	int32 TotalBricksToSpawn = BaseBrickCount + (BricksPerWave * (CurrentWave - 1));

	AliveBricks = TotalBricksToSpawn;

	SpawnByPattern(TotalBricksToSpawn);
}

void ABThat_Spawner::OnBrickDestroyed()
{
	auto GM = GetWorld()->GetAuthGameMode<ABlastThat_GameModeBase>();
	if(GM)
	{
		GM->UnregisterBrick();
		GM->AddScore(10);
	}
}

void ABThat_Spawner::SpawnByPattern(int32 Count)
{
	if(PatternRotation.Num() == 0)
	{
		SpawnGrid(Count);
		return;
	}

	EBrickPattern Pattern = PatternRotation[(CurrentWave - 1) % PatternRotation.Num()];	
	switch (Pattern)
	{
	case EBrickPattern::Grid:
		SpawnGrid(Count);
		break;
	case EBrickPattern::Random:
		SpawnRandom(Count);
		break;
	case EBrickPattern::Pyramid:
		SpawnPyramid(Count);
		break;
	}
}

void ABThat_Spawner::SpawnGrid(int32 Count)
{
	FVector Origin = SpawnArea->GetComponentLocation();
	FVector Extent = SpawnArea->GetScaledBoxExtent();

	const float GridWidth = (GridRows - 1) * BrickSpacing.X;
	const float GridHeight = (GridColumns - 1) * BrickSpacing.Y;

	const float StartX = -GridWidth * 0.5f;
	const float StartY = -GridHeight * 0.5f;

	int32 SpawnedBricks = 0;

	for (int32 Row = 0; Row < GridRows && SpawnedBricks < Count ; Row++)
	{
		for(int32 Col = 0; Col < GridColumns && SpawnedBricks < Count ; Col++)
		{
			FVector SpawnLocation = Origin;
			SpawnLocation.X += Row * BrickSpacing.X;
			SpawnLocation.Y += (-((GridColumns - 1) * BrickSpacing.Y) * 0.5f)
				+ Col * BrickSpacing.Y;

			SpawnLocation.Y = FMath::Clamp(
				SpawnLocation.Y,
				Origin.Y - Extent.Y,
				Origin.Y + Extent.Y
			);


			ABThat_Brick* Brick =  GetWorld()->SpawnActor<ABThat_Brick>(BrickClass, SpawnLocation, FRotator::ZeroRotator);
			Brick->SpawnerRef = this;	
			SpawnedBricks++;

			if (UStaticMeshComponent* Mesh = Brick->GetMesh()) 
			{
				UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(Mesh->GetMaterial(0), Brick);
				FLinearColor RandomColor = FLinearColor::MakeRandomColor();
				DynMat->SetVectorParameterValue(FName("BrickColor"), RandomColor);
				Mesh->SetMaterial(0, DynMat);
			}

			GetWorld()->GetAuthGameMode<ABlastThat_GameModeBase>()->RegisterBrick();
		}
	}
}

void ABThat_Spawner::SpawnRandom(int32 Count)
{
	FVector Origin = SpawnArea->GetComponentLocation();
	FVector Extent = SpawnArea->GetScaledBoxExtent();

	for (int32 i = 0; i < Count; i++)
	{
		FVector Loc = Origin + FVector(
			FMath::FRandRange(-Extent.X, Extent.X),
			FMath::FRandRange(-Extent.Y, Extent.Y),
			0.f
		);

		ABThat_Brick* Brick = GetWorld()->SpawnActor<ABThat_Brick>(BrickClass, Loc, FRotator::ZeroRotator);
		Brick->SpawnerRef = this;	

		if (UStaticMeshComponent* Mesh = Brick->GetMesh())
		{
			UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(Mesh->GetMaterial(0), Brick);
			FLinearColor RandomColor = FLinearColor::MakeRandomColor();
			DynMat->SetVectorParameterValue(FName("BrickColor"), RandomColor);
			Mesh->SetMaterial(0, DynMat);
		}

		GetWorld()->GetAuthGameMode<ABlastThat_GameModeBase>()->RegisterBrick();
	}
}

void ABThat_Spawner::SpawnPyramid(int32 Count)
{
	FVector Origin = SpawnArea->GetComponentLocation();
	int32 Spawned = 0;
	int32 Row = 0;

	while (Spawned < Count)
	{
		int32 RowCount = Row + 1;
		float StartY = -Row * BrickSpacing.Y * 0.5f;

		for (int32 i = 0; i < RowCount && Spawned < Count; i++)
		{
			FVector Loc = Origin;
			Loc.X += Row * BrickSpacing.X;
			Loc.Y += StartY + i * BrickSpacing.Y;

			ABThat_Brick* Brick = GetWorld()->SpawnActor<ABThat_Brick>(BrickClass, Loc, FRotator::ZeroRotator);
			Brick->SpawnerRef = this;
			Spawned++;

			if (UStaticMeshComponent* Mesh = Brick->GetMesh())
			{
				UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(Mesh->GetMaterial(0), Brick);
				FLinearColor RandomColor = FLinearColor::MakeRandomColor();
				DynMat->SetVectorParameterValue(FName("BrickColor"), RandomColor);
				Mesh->SetMaterial(0, DynMat);
			}

			GetWorld()->GetAuthGameMode<ABlastThat_GameModeBase>()->RegisterBrick();
		}
		Row++;
	}
}

void ABThat_Spawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

