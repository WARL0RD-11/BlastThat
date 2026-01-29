// Fill out your copyright notice in the Description page of Project Settings.


#include "Breakable/BThat_Brick.h"
#include "GameMode/BlastThat_GameModeBase.h"
#include "Spawner/BThat_Spawner.h"
#include "Powerups/BThat_PowerUpBase.h"	


ABThat_Brick::ABThat_Brick()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BrickMesh"));
	RootComponent = Mesh;

	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Mesh->SetCollisionObjectType(ECC_WorldDynamic);
	Mesh->SetGenerateOverlapEvents(true);

	Mesh->SetNotifyRigidBodyCollision(true);
	Mesh->SetCollisionProfileName("BlockAll");

}

void ABThat_Brick::BeginPlay()
{
	Super::BeginPlay();	
}

void ABThat_Brick::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABThat_Brick::TakeHit()
{
	Health--;
	if(Health <= 0)
	{
		if (PowerUpPool.Num() > 0 && FMath::FRand() <= PowerUpDropChance)
		{
			const int32 Index = FMath::RandRange(0, PowerUpPool.Num() - 1);
			TSubclassOf<ABThat_PowerUpBase> ChosenPowerUp = PowerUpPool[Index];

			if (ChosenPowerUp)
			{
				GetWorld()->SpawnActor<ABThat_PowerUpBase>(
					ChosenPowerUp,
					GetActorLocation(),
					FRotator(0.f, 90.f, 0.f)
				);
			}
		}

		if(SpawnerRef)
		{
			SpawnerRef->OnBrickDestroyed();
		}
		Destroy();
	}
}

