// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/ChargeCharacterBase.h"
#include "AbilitySystemComponent.h"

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

void AChargeCharacterBase::InitializePrimaryAttributes() const
{
	check(IsValid(GetAbilitySystemComponent()));
	check(DefaultPrimaryAttributes);
	const FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	const FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(DefaultPrimaryAttributes, 1.f, ContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), GetAbilitySystemComponent());
}

