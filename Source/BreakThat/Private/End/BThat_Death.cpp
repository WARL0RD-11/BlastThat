// Fill out your copyright notice in the Description page of Project Settings.


#include "End/BThat_Death.h"


// Sets default values
ABThat_Death::ABThat_Death()
{

	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wall Mesh"));
	RootComponent = Mesh;

	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Mesh->SetCollisionObjectType(ECollisionChannel::ECC_WorldStatic);
	Mesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);
	Mesh->SetGenerateOverlapEvents(false);

	Mesh->SetSimulatePhysics(false);

}

void ABThat_Death::BeginPlay()
{
	Super::BeginPlay();
	
}

