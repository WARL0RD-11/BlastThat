// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BThat_Death.generated.h"

UCLASS()
class BREAKTHAT_API ABThat_Death : public AActor
{
	GENERATED_BODY()
	
public:	
	ABThat_Death();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;


	
	
};
