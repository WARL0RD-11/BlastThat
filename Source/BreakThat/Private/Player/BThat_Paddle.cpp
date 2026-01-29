// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/BThat_Paddle.h"	
#include "Ball/BThat_Ball.h"



ABThat_Paddle::ABThat_Paddle()
{
	PrimaryActorTick.bCanEverTick = true;

	PaddleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PaddleMesh"));
	RootComponent = PaddleMesh;	

	AutoPossessPlayer = EAutoReceiveInput::Player0;

	CurrentMoveSpeed = BaseMoveSpeed;
	BoostMultiplier = 2.0f;

}

void ABThat_Paddle::LaunchBall()
{
	if (!Ball) return;

	FVector Dir = GetLaunchDirection(Ball->GetActorLocation().Y);
	Ball->Launch(Dir);
}

FVector ABThat_Paddle::GetLaunchDirection(float BallX) const
{
	float Offset = (BallX - GetActorLocation().Y) / HalfWidth;
	Offset = FMath::Clamp(Offset, -1.f, 1.f);
	return FVector(1.f, Offset, 0.f).GetSafeNormal();
}

void ABThat_Paddle::ActivateBoost()
{
	CurrentMoveSpeed = BaseMoveSpeed * BoostMultiplier;

	GetWorld()->GetTimerManager().ClearTimer(BoostTimer);

	if (PaddleMesh && FastMaterial)
	{
		PaddleMesh->SetMaterial(0, FastMaterial);
	}

	GetWorld()->GetTimerManager().SetTimer(
		BoostTimer,
		this,
		&ABThat_Paddle::DeactivateBoost,
		BoostDuration,
		false
	);
}

void ABThat_Paddle::DeactivateBoost()
{
	CurrentMoveSpeed = BaseMoveSpeed;

	if (PaddleMesh && OriginalMaterial)
	{
		PaddleMesh->SetMaterial(0, OriginalMaterial);
	}
}

void ABThat_Paddle::BeginPlay()
{
	Super::BeginPlay();

	if (BallClass)
	{
		Ball = GetWorld()->SpawnActor<ABThat_Ball>(BallClass);
		Ball->StickToPaddle(this);
	}

	if (PaddleMesh)
	{
		OriginalMaterial = PaddleMesh->GetMaterial(0);
	}
	
}

void ABThat_Paddle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABThat_Paddle::Move(float Value)
{

	if (FMath::IsNearlyZero(Value))
	{
		return;
	}

	FVector MoveDelta = FVector(
		0.f,
		Value * CurrentMoveSpeed * GetWorld()->GetDeltaSeconds(),
		0.f
	);

	FHitResult Hit;
	AddActorWorldOffset(MoveDelta, true, &Hit);
}	

