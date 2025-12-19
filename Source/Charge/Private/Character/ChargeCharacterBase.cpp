// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/ChargeCharacterBase.h"

// Sets default values
AChargeCharacterBase::AChargeCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;

	Weapon = CreateDefaultSubobject<USkeletalMeshComponent>("Weapon");
	Weapon->SetupAttachment(GetMesh(), FName("WeaponHandSocketRight"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);


}

UAbilitySystemComponent* AChargeCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AChargeCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AChargeCharacterBase::InitAbilityActorInfo()
{
}

