// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "BThat_GameInstance.generated.h"

/**
 * 
 */
UCLASS()
class BREAKTHAT_API UBThat_GameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite)
	int32 PersistentScore = 0;

	void SetScore(int32 NewScore);
	
};
