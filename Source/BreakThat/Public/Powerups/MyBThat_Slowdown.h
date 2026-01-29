// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Powerups/BThat_PowerUpBase.h"
#include "MyBThat_Slowdown.generated.h"

/**
 * 
 */
UCLASS()
class BREAKTHAT_API AMyBThat_Slowdown : public ABThat_PowerUpBase
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Slow")
	float SlowMultiplier = 0.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Slow")
	float Duration = 5.f;

	virtual void OnCollected(class ABThat_Paddle* Paddle) override;
	
	
};
