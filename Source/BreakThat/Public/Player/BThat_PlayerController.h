// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "BThat_PlayerController.generated.h"

/**
 * 
 */
UCLASS()
class BREAKTHAT_API ABThat_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ABThat_PlayerController();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	TObjectPtr<AActor> LevelCamera;

protected:
	virtual void SetupInputComponent() override;	
	virtual void BeginPlay() override;

private:

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<class UInputMappingContext> MappingContext;


	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<class UInputAction> MoveAction;


	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<class UInputAction> LaunchAction;



	//---------------Functions------------------
	void MovePaddle(const FInputActionValue& Value);
	void LaunchBall(const FInputActionValue& Value);

};
