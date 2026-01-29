// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/BThat_PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Player/BThat_Paddle.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraActor.h"


ABThat_PlayerController::ABThat_PlayerController()
{
	bAutoManageActiveCameraTarget = false;
}

void ABThat_PlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (TObjectPtr<UEnhancedInputLocalPlayerSubsystem> InputSubsystem = ULocalPlayer::
		GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		InputSubsystem->AddMappingContext(MappingContext, 0);
	}
}	

void ABThat_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABThat_PlayerController::MovePaddle);
		EIC->BindAction(LaunchAction, ETriggerEvent::Triggered, this, &ABThat_PlayerController::LaunchBall);
	}
}

void ABThat_PlayerController::MovePaddle(const FInputActionValue& Value)
{
	ABThat_Paddle* Paddle = Cast<ABThat_Paddle>(GetPawn());
	check(Paddle);

	Paddle->Move(Value.Get<float>());
}

void ABThat_PlayerController::LaunchBall(const FInputActionValue& Value)
{
	ABThat_Paddle* Paddle = Cast<ABThat_Paddle>(GetPawn());
	check(Paddle);

	Paddle->LaunchBall();
}
