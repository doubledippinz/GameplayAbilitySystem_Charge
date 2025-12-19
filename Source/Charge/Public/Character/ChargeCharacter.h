// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/ChargeCharacterBase.h"
#include "Interaction/TargetInterface.h"
#include "ChargeCharacter.generated.h"

class ITargetInterface;
class UCameraComponent;
/**
 * 
 */
UCLASS()
class CHARGE_API AChargeCharacter : public AChargeCharacterBase
{
	GENERATED_BODY()

public:
	AChargeCharacter();

	virtual void Tick(float DeltaSeconds) override;

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

private:
	void ViewTrace();

	TScriptInterface<ITargetInterface> LastActor;
	TScriptInterface<ITargetInterface> ThisActor;

	virtual void InitAbilityActorInfo() override;

protected:
	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	TObjectPtr<UCameraComponent> Camera;
};






























