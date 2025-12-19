// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/ChargeCharacterBase.h"
#include "Interaction/TargetInterface.h"
#include "ChargeEnemy.generated.h"

/**
 * 
 */
UCLASS()
class CHARGE_API AChargeEnemy : public AChargeCharacterBase, public ITargetInterface
{
	GENERATED_BODY()

public:
	AChargeEnemy();

	//Enemy Interface
	virtual void HighlightActor() override;
	virtual void UnHighlightActor() override;

protected:
	virtual void BeginPlay() override;
	virtual void InitAbilityActorInfo() override;
};
