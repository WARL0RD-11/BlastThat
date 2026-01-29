// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BThat_Brick.generated.h"

UCLASS()
class BREAKTHAT_API ABThat_Brick : public AActor
{
	GENERATED_BODY()
	
public:	
	virtual void Tick(float DeltaTime) override;
	ABThat_Brick();
	void TakeHit();

	UPROPERTY()
	TObjectPtr<class ABThat_Spawner> SpawnerRef;

	UStaticMeshComponent* GetMesh() const { return Mesh; }	


	UPROPERTY(EditDefaultsOnly, Category = "PowerUp")
	float PowerUpDropChance = 0.25f;

	UPROPERTY(EditDefaultsOnly, Category = "PowerUp")
	TArray<TSubclassOf<class ABThat_PowerUpBase>> PowerUpPool;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere)
	int32 Health = 1;

	

private:	
		
};
