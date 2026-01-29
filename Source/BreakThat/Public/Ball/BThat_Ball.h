// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BThat_Ball.generated.h"

UCLASS()
class BREAKTHAT_API ABThat_Ball : public AActor
{
	GENERATED_BODY()
	
public:	
	ABThat_Ball();
	virtual void Tick(float DeltaTime) override;

	void Launch(const FVector& Direction);
	void StickToPaddle(AActor* CPaddle);

	UPROPERTY(EditAnywhere)
	float PaddleOffsetX;

	UPROPERTY(EditAnywhere)
	float PaddleOffsetY;

	void ApplySlow(float SlowMultiplier, float Duration);

	UPROPERTY(EditAnywhere)
	TObjectPtr<class USoundBase> BrickSound;

	UPROPERTY(EditAnywhere)
	TObjectPtr<class USoundBase> WallSound;

	UPROPERTY(EditAnywhere)
	TObjectPtr<class USoundBase> PaddleSound;

	UPROPERTY(EditAnywhere)
	float MoveSpeed;

	UPROPERTY(EditAnywhere)
	float SpeedMultiplier;


	UPROPERTY()
	TObjectPtr<UMaterialInterface> OriginalMaterial;


	UPROPERTY(EditDefaultsOnly, Category = "FX")
	TObjectPtr<UMaterialInterface> SlowMaterial;


protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;

	FVector Velocity;

	bool bStuck;
	AActor* Paddle;

	void HandleHit(const FHitResult& Hit);
private:		
	float BaseSpeed = 1600.f;
	FTimerHandle SlowTimer;

	void ClearSlow();
};
