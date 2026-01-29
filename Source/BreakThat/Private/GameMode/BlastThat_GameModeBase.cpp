// Fill out your copyright notice in the Description page of Project Settings.


#include "GameMode/BlastThat_GameModeBase.h"
#include "Player/BThat_PlayerController.h"
#include "Spawner/BThat_Spawner.h"
#include "EngineUtils.h"
#include "GI/BThat_GameInstance.h"  
#include "Kismet/GameplayStatics.h"

ABlastThat_GameModeBase::ABlastThat_GameModeBase()
{
	PlayerControllerClass = ABThat_PlayerController::StaticClass();
	BrickCount = 0;
}

void ABlastThat_GameModeBase::RegisterBrick()
{
	BrickCount++;
}

void ABlastThat_GameModeBase::UnregisterBrick()
{
	BrickCount--;

	if(BrickCount <= 0)
	{
		BrickSpawner->SpawnNextWave();
	}
}

void ABlastThat_GameModeBase::AddScore(int32 Points)
{
	Score += Points;
	OnScoreChanged.Broadcast(Score);
}

void ABlastThat_GameModeBase::BeginPlay()
{
	Super::BeginPlay();

	for (TActorIterator<ABThat_Spawner> It(GetWorld()); It; ++It)
	{
		BrickSpawner = *It;
		break;
	}
}

void ABlastThat_GameModeBase::HandleDeath()
{
	if (UBThat_GameInstance* GI = Cast<UBThat_GameInstance>(GetGameInstance()))
	{
		GI->PersistentScore = Score;
	}

	FTimerHandle TempHandle;
	GetWorld()->GetTimerManager().SetTimer(
		TempHandle,
		this,
		&ABlastThat_GameModeBase::OpenEndLevel,
		0.1f,
		false
	);
}

void ABlastThat_GameModeBase::OpenEndLevel()
{
	UE_LOG(LogTemp, Warning, TEXT("OPENING END LEVEL"));
	UGameplayStatics::OpenLevel(this, FName("EndLevel"));
}