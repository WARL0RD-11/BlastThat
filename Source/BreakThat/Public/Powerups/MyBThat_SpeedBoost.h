// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Powerups/BThat_PowerUpBase.h"
#include "MyBThat_SpeedBoost.generated.h"

/**
 * 
 */
UCLASS()
class BREAKTHAT_API AMyBThat_SpeedBoost : public ABThat_PowerUpBase
{
	GENERATED_BODY()
	
	
protected:
	virtual void OnCollected(class ABThat_Paddle* Paddle) override;
};
