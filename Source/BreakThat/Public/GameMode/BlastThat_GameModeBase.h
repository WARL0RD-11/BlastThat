// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BlastThat_GameModeBase.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);

UCLASS()
class BREAKTHAT_API ABlastThat_GameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void AddScore(int32 Points);

	UFUNCTION(BlueprintCallable)
	int32 GetScore() const { return Score; }

	UPROPERTY(BlueprintAssignable, Category = "Game")
	FOnScoreChanged OnScoreChanged;

	void HandleDeath();

protected:
	virtual void BeginPlay() override;
	UPROPERTY()
	TObjectPtr<class ABThat_Spawner> BrickSpawner;

	void OpenEndLevel();

public:
	ABlastThat_GameModeBase();

	void RegisterBrick();	
	void UnregisterBrick();

	int32 BrickCount;
	int32 Score = 0;
	
};
