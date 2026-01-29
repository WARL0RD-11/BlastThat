// Fill out your copyright notice in the Description page of Project Settings.


#include "Powerups/BThat_PowerUpBase.h"
#include "Player/BThat_Paddle.h"


// Sets default values
ABThat_PowerUpBase::ABThat_PowerUpBase()
{
	PrimaryActorTick.bCanEverTick = true;

	PowerUpMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PowerUpMesh"));
	RootComponent = PowerUpMesh;

	PowerUpMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PowerUpMesh->SetGenerateOverlapEvents(true);

	PowerUpMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	PowerUpMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);

	PowerUpMesh->OnComponentBeginOverlap.AddDynamic(this, &ABThat_PowerUpBase::OnOverlap);	

	SetLifeSpan(5.f);

}

void ABThat_PowerUpBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABThat_PowerUpBase::OnCollected(ABThat_Paddle* Paddle)
{

}

void ABThat_PowerUpBase::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ABThat_Paddle* Paddle = Cast<ABThat_Paddle>(OtherActor))
	{
		OnCollected(Paddle);
		Destroy();
	}
}

void ABThat_PowerUpBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector MoveDelta = FVector(
		-FallSpeed * DeltaTime,
		0.f,
		0.f
	);

	FHitResult Hit;
	AddActorWorldOffset(MoveDelta, true, &Hit);

}

