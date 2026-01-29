// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BThat_PowerUpBase.generated.h"

UCLASS()
class BREAKTHAT_API ABThat_PowerUpBase : public AActor
{
	GENERATED_BODY()
	
public:	
	ABThat_PowerUpBase();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY()
	float FallSpeed = 300.f;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "PowerUp")
	TObjectPtr<UStaticMeshComponent> PowerUpMesh;	

	UFUNCTION()
	virtual void OnCollected(class ABThat_Paddle* Paddle);

	UFUNCTION()
	void OnOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	
};
